# An RPN calculator
---

I'm writing this as precursor to my [vector language](https://github.com/wrzeczak/vectorlang). Next I'll add shunting.

To compile:
```
gcc -o nob nob.c
./nob
```

This will produce three executables. `wcalc.exe` takes in an RPN string as an argument:
```
./wcalc 3 4 2 1 - + +
[] 3 4 2 1 - + +  = 8.000000
```
`wcalc_repl.exe` is a REPL version:
```
./wcalc_repl
?> 3 4 2 1 - * +
--> 7.000000
?> q
Exiting...
```
Type `q` to exit it.
`wcalc_test.exe` is a testing program. It will test a bunch of expressions for correctness.