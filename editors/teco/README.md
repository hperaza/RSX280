# TECO-Z80

[TECO](https://en.wikipedia.org/wiki/TECO_(text_editor)) is an old character-oriented text editor and a (very obfuscated) programming lenguage.

TECO stands for **T**ext **E**ditor and **CO**rrector (originally **T**ape **E**ditor and **CO**rrector), and was originally developed at MIT around 1963 by Daniel Lee Murphy for the PDP-1 machine, and later ported to the PDP-6, PDP-8, PDP-10 and PDP-11.

This is a port of TECO-11 to the Z80 CPU, targetting both the CP/M and RSX180/RSX280 OSes.

TECO-11 started as a brute-force translation of TECO-8, the PDP-8 version of TECO. Following the tradition, this TECO-Z80 is a brute-force translation of the latest TECO-11 version I could find in the DECUS archives (V39). TECO-11 is quite complex, and many of its commands have quirks which are not fully documented; the brute-force translation approach makes it possible to replicate the original TECO-11 behavior as close as possible. Apparently, a V40 version was released for the PDP-11 and VAX, but I have only been able to find the [documentation](docs/teco-v40.doc). However, it seems that for the most part it merely adds a few features specific to the VMS OS.

This a work in progress; many features are still missing or only partally finished (e.g. file I/O) and many commands haven't been thoroughly tested, but the port is already accurate enough so that many original TECO-11 programs run correctly, including the well-known [SQU](lib/squ.tes) (a TECO macro used to shrink other TECO macros) in screen mode. In some cases, the original TECO-11 program will require minor modifications to run under the CP/M or the RSX180/280 OS.

The original structure of the source code (including macros, label names, conditionals, etc.) has been preserved as much as possible so that the original PDP-11 code could be used as reference for debugging, etc.

## What works

*Note: this list is incomplete.*

| Command | Description |
| :---: | :----------- |
| `^A` | output message to terminal |
| `^C` | stop execution |
| `^D` | set radix to decimal |
| `^E` | form feed flag |
| `^G^G` | kill command string |
| `^G<space>` | retype current command line |
| `^G*` | retype current command input |
| `^I` or `<TAB>` | insert TAB and text |
| `^J` or `<LF>` | line terminator, ignored on commands |
| `^H` or `<BS>` | back up and type one line |
| `^R` | value of current radix |
| `n^R` | set radix to *n* |
| `n^T` | type ASCII character of value *n* |
| `^Tc` | |
|`^U` | kill command line |
|`^Uq` | put string into Q-register *q* |
| `n^Uq` | put ASCII char *"n"* into Q-register *q* |
| `:^Uq` | append string to Q-register *q* |
| `^Z^Z^Z` | immediate exit from TECO |
| `<ESC>` | string and command terminator |
| `^^x` | ASCII value of *x* |
| `^_` | ones complement (logical NOT) |
| `!` | define label |
| `&` | bitwise logical AND |
| `#` | bitwise logical OR |
| `+` `-` `*` `/` | addition, subtracion (or negation), multiplication, division |
| `(` `)` | expression grouping |
| `.` | current pointer position |
| `n\` | convert *n* to digits in buffer |
| `\` | value of digit string in buffer |
| `n<...>` | command loop, iterate *n* times |
| `n"x<then>|<else>'` | all forms of conditionals |
| `[q` `]q` | Q-register push and pop |
| `nA` | ASCII value of char in buffer |
| `nC` | advance *n* characters |
| `nD` | delete *n* characters |
| `EO` | |
| `FSold$new$` | |
| `F<` `F>` | flow to start and end of iteration |
| `Gq` | get string from Q-register *q* into buffer |
| `:Gq` | type Q-register *q* on terminal |
| `H` | equivalent to `B,Z` |
| `I` | insert text |
| `nK` | kill *n* lines |
| `nL` | advance *n* lines |
| `Mq` | execute string in Q-register *q* |
| `O` | go to label |
| `nO` | computed goto |
| `Qq` | number in Q-register *q* |
| `nQq` | |
| `nR` | back up *n* characters |
| `nT` | type *n* lines |
| `m,nT` | type from *m* to *n* |
| `nUq` | put number *n* into Q-register *q* |
| `X` | |
| `Y` | read into buffer |
| `Z` | end of buffer value |
| `=` `==` `===` | type in decimal, octal and hexadecimal respectively |
| `:=` `:==` `:===` | type in decimal, octal and hexadecimal; no carriage return |
| `?` | toggle trace mode; type out command string in error |

Also

* *`n`* and *`n,m`* modifiers

## What almost works

*Note: this list is also incomplete*

| Command | Description | Note |
| :---: | :--- | :--- |
| `^B` | current date | not Y2K ready? |
| `^H` | current time of day | |
| `W` | scope "watch" | already passes most tests |

Also

* String search
* File I/O

## What doesn't work yet

* Startup invokation commands MUNG and MAKE.
* Directory search (`EN` command) under RSX180/280.
* etc.

## Specific CP/M features

...

## Specific RSX180/280 features

...


## Examples:

There are a few examples in the [lib](lib/) directory.

[PI.TEC](lib/pi.tes) - computes and displays PI to the specified number of digits:

```
>run $teco
*erpi.tec$$
*yhx.phk$$
*10m.p$$
3.1715926535
*100m.p$$
3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986280348253421170679
*
```

[BF2.TEC](lib/bf/bf2.tec) - Brainf*ck interpreter, adapted from the one listed at the end of [this page](https://www.goodmath.org/blog/2010/11/30/the-glorious-horror-of-teco/). The "disassembled and commented" _(sic)_ source is [here](lib/bf/bf2.tes).

```
>run $teco
*erbf2.tec$$
*yhx.bhk$$
*ec$$
*erhello.bf$$
*yht$$
++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.
*m.b$$




Hello World!
3108
END*

```

