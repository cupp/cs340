# CS 340 (Concurrent Processing)

Course materials for CS 340 at Pepperdine University, Spring 2027.

The main text is [*Operating Systems: Three Easy Pieces*](https://pages.cs.wisc.edu/~remzi/OSTEP/) (OSTEP), which is free online.

## Lessons

Slides, solutions and demo code are added after each class meets.

| Lesson | Date | Topic | Reading | Materials |
|---|---|---|---|---|
| 1 | Mon Jan 11 | The process abstraction | OSTEP 4 | [Handout](handouts/lesson1-handout.md) |
| 2 | Tue Jan 12 | Process API: `fork`, `exec` and `wait` | OSTEP 5 | [Handout](handouts/lesson2-handout.md) |
| 3 | Thu Jan 14 | File descriptors, pipes and signals | OSTEP 5 | [Handout](handouts/lesson3-handout.md) |
| 4 | Tue Jan 19 | System calls and traps | OSTEP 6, through 6.2 | [Handout](handouts/cs340-lesson04-handout.md) |
| 5 | Thu Jan 21 | Context switches and timer interrupts | OSTEP 6, from 6.3 to the end | [Handout](handouts/cs340-lesson05-handout.md) |

## Problem sets

| Problem set | Released | Due | Materials |
|---|---|---|---|
| 1. Processes and System Calls | Thu Jan 14 | Mon Jan 25 | [Statement (PDF)](problem-sets/cs340-ps1/cs340-ps1.pdf), [starter files (zip)](problem-sets/cs340-ps1/cs340-ps1-starter.zip) |

The starter files can also be read here: [`pipestat.c`](problem-sets/cs340-ps1/pipestat.c), [`capture_review.c`](problem-sets/cs340-ps1/capture_review.c) and the [`Makefile`](problem-sets/cs340-ps1/Makefile). They need Linux, with `gcc` and `make`.
