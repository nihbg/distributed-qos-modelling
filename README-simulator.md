# Simulator — what this code does

1998 graduation-work discrete-event simulator (NSH) of
**distributed processing and end-to-end QoS** for a chain of
processing devices. Not a general framework: one hard-wired topology,
swept over load parameters, printing mean end-to-end request latency
and its Student-t confidence half-width.

## Build

```sh
make            # build/build/dpqossim2 (canonical)
make all        # all 25 standalone simulators in build/
make run        # build + run dpqossim2, capture build/dpqossim2.{out,err}
make check      # smoke-test dpsim (exit 0) and dpqossim2 (QoS points)
make clean
```

Compiler: `g++ -std=gnu++98 -O2 -Wall -Wextra -Icompat` (see
`Makefile`). The `.c` files are C++ (classes, templates, `iostream`);
compiling with `gcc` or linking the `.c` files together fails — every
file has its own `main()` and all shared code is header-only.

## Topology simulated (`process/dpqossim2.c:main`)

Request flow, in order, with a `CALC*` statistics tap after each stage:

```
RG1/RG2 ──> CL1 ──> ORB1 ──> CL2 ──> CS1 ──> CL3 ──> ORB2 ──> CL4
             (also 9 LOCALLOAD generators feeding CL1..CL4, ORB1/2, CS1)
```

- `COMMLINE` (CL1–CL4): propagation `length/signalspeed`
  (20000 m at 1e8 m/s) + `len/throughput` (100 Mbit/s) +
  `protocoldelay` (440 µs).
- `ORB` (ORB1/2): `delayperrequest` + `len/throughput` (20 Mbit/s) +
  `len * marshaldelay` (2 µs/bit).
- `CS` (CS1): same form at 1 Mbit/s (the bottleneck).
- `requestgeneratorT`: Poisson arrivals (`cexpdistr` on the
  `MATH/random.h` LCG/`rnd()`), exponential request lengths.
  Types: `CHAT1`, `CHAT2`, `LOCALLOAD` (background load, discarded
  after its stage, not measured).
- `CALC` / `CALCSTAT`: collect `tproc - tcreated` (end-to-end) and
  `tproc - taccepted` (per-stage) into `statsC`.
- `statT` (the dpqossim2 addition): batches samples into extracts,
  skips warm-up, and stops when the Student-t relative deviation
  `stat.d() / stat.av <= dmax` (0.05), with caps on extract size and
  events per state. The outer loop then sweeps `RG1`'s request
  length (`setN`, 1 → 24000 by 200) and prints
  `N  mean_latency  deviation` per point (stdout, scientific).

## Variants

- `process/dpsim.c` — earliest complete version, fixed 600k events,
  prints per-stage `CALC` summaries to stdout. Exits 0.
- `process/dpqossim.c` — same, but runs a fixed event count and
  prints busy fractions to stderr. Exits 0.
- `process/dpqossim1.c` — intermediate draft: unfinished `STAT`
  class (declared, never instantiated); see fixes below.
- `process/dpqossim2.c` — canonical, complete version (see above).
  Byte-identical to `dpqossim3.c`, `N19dpqossim2.c`, `N20dpqossim2.c`
  (verified: identical output).
- `process/N01…N20dpqossim2.c` — parameter sweeps of dpqossim2:
  mostly the same code, differing only in `main()` generator
  parameters — chat `lambda`/`N`, and `LOCALLOAD` lambdas for
  CL/ORB/CS (e.g. N01: CL local-load 900, ORB 480; N02: CL 100,
  ORB 480 …). They sweep `RG1.setlambda` (1 → 1000 by 50), not
  `setN`, so their stdout first column is lambda.

## Engine (shared, header-only)

| Component | Role |
|---|---|
| `EVENT/event.h` | `eventarray`: free/engaged doubly-linked event lists, `chain()`/`rechain()` insertion, `happen()` advances `now()` to the earliest event and dispatches `eventproc::onhappen`. Initial pool 50 events, chunked +50 when exhausted. |
| `process/process.h` | `processT`: base device — FIFO `Queue<requestT>`, `READY`/`BUSY`, `accept()`/`processfirst()`/`endprocess()`, busy-time accounting, `calc` tap and `next` forwarding. |
| `queue/queue.h` | `Queue<T>` / `Queueelem<T>` templates, `MAX_LEN_OF_QUEUE` 10000. |
| `proc/request.h` | `requestT`: id, `tcreated`/`taccepted`/`trproc`/`tproc`, `len`, `type`. |
| `reqgen/reqgen.h` | `requestgeneratorT : processT`: Poisson self-rescheduling generator. |
| `MATH/random.h`, `MATH/distr.h` | `rnd()` (combined LCGs, fixed seeds — deterministic runs), exponential distributions. |
| `MATH/Statistics.h`, `MATH/Student.h` | `statsC` (mean / standard deviation / Student-t `d()`), Student tables. |
| `stat/stat.h` | `statT`: extract/skip/stop state machine described above. |

## Fixes applied to make it build and run on a modern compiler

1. **Include paths** — every absolute `/home/nsh/...` include
   made relative to the including file (`../EVENT/event.h`,
   `../queue/queue.h`, `"request.h"`, `"dobj.h"`, …). The two
   `/home/nsh/c/random.h` references (in `ttd++.c`,
   `var/ttd++.c`) point at the surviving copy, `MATH/random.h`.
   `MATH/Statistics.{h,c}` now include `"Student.h"` locally.
   Verified: no `/home/nsh` remains in any `*.h`/`*.c`/`*.cpp`.
2. **`<iostream.h>`** — removed from modern standard libraries.
   `compat/iostream.h` (via `-Icompat`) forwards to `<iostream>`
   and `using namespace std;`, preserving unqualified
   `cout`/`cerr`/`ios::scientific`. `MATH/Student.h` now includes
   it itself instead of relying on the includer.
3. **Extra qualification inside class bodies** — `event::event()`,
   `eventarray::print()`, … in `EVENT/event.h` and
   `requestgeneratorT::eprocT::eprocT` in `reqgen/reqgen.h`
   were errors (not just warnings) in GCC 15; the redundant
   qualification was removed from the declarations only.
4. **Missing `return` (the runtime crash)** — `process()`,
   `eventarray::remove()` and `eventarray::happen()` fell off the
   end of non-`void` functions. Tolerated in 1998, GCC 15 emits
   `ud2` (SIGILL) at the end of such functions, so the first event
   died. Added `return NULL;` (callers ignored the value) to the
   three `process()` overrides in every `process/*.c`,
   `processT::process`, and `return p;` / `return ENGA->next;` in
   `event.h`. The return value was unused throughout.
5. **Uninitialised `next`** — `COMMLINE`, `ORB` and `CALC`
   constructors passed the not-yet-constructed member `next`
   (and, for `ORB`, `prev`) to the base constructor instead of
   `next_`. Fixed to `next_` in all `process/*.c`; output is
   byte-identical, since `main()` calls `setnext()` on every
   device before the first event.
6. **`dpqossim1.c` draft** — `STAT::initstat` definition renamed
   to the declared `STAT::initSTAT`, and the four referenced but
   never-defined `STAT` statics (`C1`, `C3`, `C4`, `deltamax`)
   defined as `0.0`. `STAT` is never instantiated there.

## Observed behaviour

- `make check`: `dpsim` exits 0 with 129 stdout lines;
  `dpqossim2` prints 13 QoS points then exits **24**.
- Exit 24 is `processT::accept`: `q->n_elements > MAX_LEN_OF_QUEUE-3`
  (9997) — the `CS1` queue saturates at the higher loads. That is
  the saturation the sweep is looking for, not a build error:
  every `N*` variant either exits 0 (N12) or 24 after printing
  7–101 points; `dpqossim`/`dpqossim1` exit 0.
- Runs are deterministic (fixed `rnd()` seeds, no `rndmize()`
  call). Historic `process/*tmp.txt` outputs differ slightly from
  current runs in the 3rd–4th significant figure, consistent with
  the uninitialised-`next` UB removed in fix 5.
- Warnings remaining are benign legacy ones: implicit-int
  `main()`, `char*` string literals, unused parameters.

## Not built by the Makefile

The remaining directories (`var/`, `EVENT/ser_cli*.c`, `chat/`,
`dchat*`, `line/`, `proc/proc.c`, `ttd++.c`, …) are standalone
1996–98 experiments / earlier drafts with their own `main()`s,
some using the also-removed `<std/exception.h>`. They are kept
for reference; only their include paths were made relative.
