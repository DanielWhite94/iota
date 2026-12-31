## Introduction
iota aims to be a tiny C chess engine, supporting the full rules of chess, as
well as a standard protocol. More precisely, it aims to:

1. support (a subset of) a standard protocol (UCI or CECP) such that a full game
can be played, and
2. for every *legal position* in which a legal move exists, be able to give one.

Where we define a *legal position* as one which can be reached from the initial
position by a sequence of legal moves. It includes the full game state. While it
may be arbitrary, we require a standard protocol because one could imagine a
pathological protocol where the GUI sends a list of legal moves, from which the
engine then selects one. This would reduce the exercise to writing the smallest
program which repeatedly chooses the first move (say).

For the first criteria we use the UCI protocol, in particular the following
commands are used: 'uci'/'uciok', 'isready'/'readyok', 'position' and
'go'/'bestmove'. While iota does obey the second requirement - so accepting
en-passent captures, under-promotions and castling - it will never castle
itself. Note that this is not a violation because if we have the option to
castle, then we always have the alternatives of simply moving either one of the
king or rook toward the other.

## What counts as a chess program?
I would like to give thanks to H. G. Muller (HGM) both for his engine MicroMax
and its description, and also for his practical
[definition](http://home.hccnet.nl/h.g.muller/definition.txt) of a chess
program:
> A Chess program is a program that can finish more than 50% of the games it
> plays against an opponent that plays moves randomly chosen from the set of
> Chess moves that are legal from the current position according to the FIDE
> rules.

HGM's definition is a practical one, and rightly doesn't disqualify an engine
for a rare bug. However, for a program this small, 50% is too generous.
Against a random mover, an engine could ignore castling and en passant
entirely and still finish most of its games. The smallest program would then
be the one which skips the most rules.

iota therefore takes a stricter view: the rules are not a matter of
percentages. It should accept every legal move and always have one to give in
reply, however rare the position. A bug here is still just a bug, but it is
one to be fixed, not one to be budgeted for. What iota does not promise is to
play *well*. It makes the first legal move it finds, and usually fails to beat
even an opponent moving at random.

## What counts as size/source code?
It's all arbitrary really isn't it? But here's my take.

Size is measured in bytes of source, so it matters what may be left out of it. A
compiler flag may say *how* to read the source, but not *what the program is*.
For example passing code or data in via `-D` or `-include` is not allowed, as
this simply moves part of the program onto the command line. Nor is linking with
anything beyond the standard C library.

More precisely, iota must build with a mainstream compiler, using at most a flag
to select the C standard, plus optimisation and warning flags which are not
needed for correctness. A plain `gcc iota.c` is enough for gcc 13. Compilers
which reject older C by default need `-std=gnu89`.

## Size over time
`make size` strips comments and unneeded whitespace, and prints what is left.
These milestones are all measured that way:

- 5 Feb 2015: 1204 bytes, the first version to handle every kind of move
- 20 Mar 2015: 1045 bytes, after six weeks of small savings
- 29 Dec 2026: 799 bytes, by treating moves as 4 characters of text
- 29 Dec 2026: 681 bytes, with new piece codes and a new step table
- 29 Dec 2026: 655 bytes, after many smaller savings
- 30 Dec 2026: 642 bytes, with a formula in place of the step table

## How fast must it be?
iota must always reply, with a limit on how long that can take, rather than
merely being very likely to. It must also be quick enough in practice to finish
a full game at an ordinary time control on ordinary hardware.

So a brute force approach which takes years per move is not allowed, even though
it would get there eventually. Nor is one which guesses at random until it finds
a legal move, unless it has a guaranteed fallback.

## iota in a QR code
A QR code can hold at most 2953 bytes, which is enough for a complete chess
program: not a link to one, but the executable itself. Fitting the best engine
you can into a single code is a fun challenge. See
[pawnprint](https://github.com/DanielWhite94/pawnprint) for one which uses all
of that space and actually tries to win.

iota needs less than half of it. `make qr` builds iota as a Linux x86-64
executable which needs no other files, not even a C library, and writes its QR
code to `qr/iota.png`. This needs `qrencode` and `zbarimg`, the latter to check
that the code reads back correctly. To turn the picture into an engine again:

    zbarimg -q --raw -Sbinary qr/iota.png > engine
    chmod +x engine

Many phone apps expect a QR code to hold text, and so may damage the program.

The executable is compiled from the same `iota.c`. The other files in `qr/`
only replace the C library and the usual executable header. They are not needed
to build iota normally, so are not counted in its size, which is still measured
in bytes of source.

Here is the whole engine:

![iota as a QR code](qr/iota.png)
