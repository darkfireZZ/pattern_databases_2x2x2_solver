
# Pattern Databases 2x2x2 solver

This is a little demo program I wrote for a presentation of the paper _Pattern Databases_ by Culberson and Schaeffer [[1]](#1).
The program applies the IDA* algorithm with Pattern Database heuristics to find optimal solutions for the 2x2x2 Rubik's Cube.

The heuristics can be disabled at compile time.
Compile with `make PATTERN_DATABASE=1` to enable the pattern database heuristic.
By default the heuristic is disabled.

On my personal laptop, enabling the benchmark improves the performance of the solver by more than 1000-fold.
See [Benchmark](#benchmark) if you want to reproduce the measurements.

## Dependencies & Installation

To compile this program, use GNU make.
Be sure to have a C99 compiler installed.
No other compile- or runtime dependencies are required.

## Benchmark

A benchmarking program is included in this code.
To run the benchmark, run
```
make bench
```
If you want to benchmark the implementation that uses the pattern database heuristic, be sure to supply the `PATTERN_DATABASE=1` argument to the `make` command.

## Tests

This code is extensively tested.
The tests can be built and run by running
```
make test
```

## License

```
This is free and unencumbered software released into the public domain.

Anyone is free to copy, modify, publish, use, compile, sell, or
distribute this software, either in source code form or as a compiled
binary, for any purpose, commercial or non-commercial, and by any
means.

In jurisdictions that recognize copyright laws, the author or authors
of this software dedicate any and all copyright interest in the
software to the public domain. We make this dedication for the benefit
of the public at large and to the detriment of our heirs and
successors. We intend this dedication to be an overt act of
relinquishment in perpetuity of all present and future rights to this
software under copyright law.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR
OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
OTHER DEALINGS IN THE SOFTWARE.

For more information, please refer to <https://unlicense.org/>
```

## References

<a id="1">[1]</a>
Joseph C. Culberson, Jonathan Schaeffer (2002).
_Pattern Databases_.
Volume 14, Issue 3, August 1998, 318-334.
https://doi.org/10.1111/0824-7935.00065

