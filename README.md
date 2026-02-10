# An RPN calculator
---

I'm writing this as precursor to my [vector language](https://github.com/wrzeczak/vectorlang). Next I'll add shunting.

To compile:
```
gcc -o nob nob.c
./nob
```

This will produce two executables. `wcalc.exe` takes in an RPN string as an argument:
```
./wcalc 3 4 2 1 - + +
[] 3 4 2 1 - + +  = 8.000000
```
`wcalcrepl.exe` is a REPL version
```
./wcalcrepl
?> 3 4 2 1 - * +
--> 7.000000
?> q
Exiting...
```
Type `q` to exit it.