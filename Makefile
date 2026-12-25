# Makefile -- discrete-event simulator of distributed processing (1998)
#
# What this builds
# ----------------
# Every simulator in process/ is a *standalone* program: it defines its
# own main(), and all shared code (EVENT/event.h, MATH/*.h, queue/,
# process/process.h, proc/request.h, reqgen/reqgen.h, stat/stat.h) is
# header-only -- definitions live in the headers, there are no .cpp
# translation units to link.  Hence each process/*.c is compiled by
# itself into one executable; linking several together would give
# duplicate main()s and duplicate header-defined globals.
#
# The files are C++ despite the .c extension (classes, templates,
# iostream), so they are compiled with g++, not gcc.
#
# Targets
# -------
#   make            build the canonical simulator, build/dpqossim2
#   make all        build every simulator variant (25 executables)
#   make run        build + run build/dpqossim2, capturing stdout/stderr
#                   into build/dpqossim2.{out,err}
#   make check      build dpqossim2, dpsim and dpqossim and smoke-run
#                   dpsim (must exit 0) and dpqossim2 (must print
#                   QoS points; queue saturation, exit 24, is expected
#                   at the highest load, see README-simulator.md)
#   make clean      remove build/
#
# Portability notes (see compat/iostream.h and README-simulator.md)
# ------------------------------------------------------------------
# * <iostream.h> was removed from the C++ standard library; -Icompat
#   supplies a shim that forwards to <iostream> and puts cout/cerr/ios
#   in the global namespace, as the 1998 code expects.
# * -std=gnu++98 keeps the pre-standard idioms (implicit-int main(),
#   char* string literals, qualified declarations now fixed in
#   EVENT/event.h / reqgen/reqgen.h) compiling.
# * All includes are relative to the including file (../EVENT/event.h,
#   "Student.h", ...); no /home/nsh/... path remains.

CXX      ?= g++
CXXFLAGS ?= -std=gnu++98 -O2 -Wall -Wextra -Icompat
# CXXFLAGS is ?= so e.g. `make CXXFLAGS="-std=gnu++98 -O0 -g -Icompat"` works;
# note -Icompat must stay in it.

BUILD_DIR ?= build

# Header-only shared code that every simulator includes.
HEADERS := $(wildcard EVENT/*.h MATH/*.h queue/*.h proc/*.h \
                       process/*.h reqgen/*.h stat/*.h compat/*.h)

# Standalone simulators (each has its own main()).
SIM_SOURCES := process/dpsim.c \
               process/dpqossim.c \
               process/dpqossim1.c \
               process/dpqossim2.c \
               process/dpqossim3.c \
               $(wildcard process/N*dpqossim2.c)
SIMULATORS  := $(patsubst process/%.c,$(BUILD_DIR)/%,$(SIM_SOURCES))

# dpqossim2 == dpqossim3 == N19/N20 (identical files); it is the
# complete, statT-based QoS version.  The N* variants are parameter
# sweeps of it (chat load / local-load lambda / request length).
CANONICAL := $(BUILD_DIR)/dpqossim2

.PHONY: all run check clean default

# Default target (first rule): just the canonical simulator.
default: $(CANONICAL)

all: $(SIMULATORS)

# Default target: just the canonical simulator.
$(CANONICAL): process/dpqossim2.c $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

# One executable per simulator source; header dependency is coarse
# (any shared header change rebuilds every simulator).
$(BUILD_DIR)/%: process/%.c $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(CANONICAL)
	./$(CANONICAL) > $(BUILD_DIR)/dpqossim2.out 2> $(BUILD_DIR)/dpqossim2.err; \
	echo "dpqossim2 exit: $$? (24 = queue saturated at highest load; see README-simulator.md)"; \
	head -n 5 $(BUILD_DIR)/dpqossim2.out; \
	echo "... $(BUILD_DIR)/dpqossim2.out: $$(wc -l < $(BUILD_DIR)/dpqossim2.out) QoS points, stderr: $(BUILD_DIR)/dpqossim2.err"

check: $(CANONICAL) $(BUILD_DIR)/dpsim $(BUILD_DIR)/dpqossim
	@./$(BUILD_DIR)/dpsim > $(BUILD_DIR)/dpsim.out 2> $(BUILD_DIR)/dpsim.err; \
	status=$$?; lines=$$(wc -l < $(BUILD_DIR)/dpsim.out); \
	echo "dpsim: exit $$status, $$lines output lines"; \
	test $$status -eq 0 && test $$lines -gt 0
	@./$(CANONICAL) > $(BUILD_DIR)/dpqossim2.out 2> $(BUILD_DIR)/dpqossim2.err; \
	status=$$?; lines=$$(wc -l < $(BUILD_DIR)/dpqossim2.out); \
	echo "dpqossim2: exit $$status (24 = expected queue saturation), $$lines QoS points"; \
	test $$lines -gt 0

clean:
	rm -rf $(BUILD_DIR)
