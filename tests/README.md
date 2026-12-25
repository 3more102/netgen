# Structural Verilog assignment regression

This native C regression checks the imported electrical node numbers, not
parser diagnostics or generated source text. It exercises the whitespace
forms from issue #107, a spaced part-select, an ordinary unspaced vector
assignment and a scalar assignment. Both supply nodes must remain distinct.

From a fresh checkout on Linux after configuring without Tcl/Tk:

```sh
./configure --without-tcl --without-tk
make -C base module
cc -Ibase tests/test_verilog_assign_whitespace.c base/libbase.o -lm -o /tmp/netgen-assign-test
/tmp/netgen-assign-test tests/verilog_assign_unspaced.v
/tmp/netgen-assign-test tests/verilog_assign_whitespace.v
```

Both commands should exit 0. On GCC 14/15/16, older unrelated Netgen
source files may need the existing compiler compatibility flags for the
base module build, e.g. `-Wno-error=implicit-function-declaration`,
`-Wno-error=int-conversion` and `-Wno-error=incompatible-pointer-types`.
Do not disable the regression's exit-status checks.
