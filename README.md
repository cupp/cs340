# CS 340 (Concurrent Processing)

Course materials for CS 340 at Pepperdine University, Spring 2027.

The main text is [*Operating Systems: Three Easy Pieces*](https://pages.cs.wisc.edu/~remzi/OSTEP/) (OSTEP), which is free online. KR is Kurose and Ross, *Computer Networking: A Top-Down Approach* (9e and 8e are the 9th and 8th editions; a section with no label is the same in both). [*Beej's Guide to Network Programming*](https://beej.us/guide/bgnet/) is a free companion for the server project.

## Lessons

Slides, solutions and demo code are added after each class meets.

| Lesson | Date | Topic | Reading | Materials |
|---|---|---|---|---|
| 1 | Mon Jan 11 | The process abstraction | OSTEP 4 | [Handout](handouts/lesson1-handout.pdf) |
| 2 | Tue Jan 12 | Process API: `fork`, `exec` and `wait` | OSTEP 5 | [Handout](handouts/lesson2-handout.pdf) |
| 3 | Thu Jan 14 | File descriptors, pipes and signals | OSTEP 5 | [Handout](handouts/lesson3-handout.pdf) |
| 4 | Tue Jan 19 | System calls and traps | OSTEP 6, through 6.2 | [Handout](handouts/cs340-lesson04-handout.pdf) |
| 5 | Thu Jan 21 | Context switches and timer interrupts | OSTEP 6, from 6.3 to the end | [Handout](handouts/cs340-lesson05-handout.pdf) |
| 6 | Mon Jan 25 | Tool lab: `gdb`, `make` and `strace` | none | [Handout](handouts/cs340-lesson06-handout.pdf), [lab files](code/cs340-lesson06-lab) |
| 7 | Tue Jan 26 | Client–server and the socket API | KR 2.1; 2.6.2 (9e) or 2.7.2 (8e) | [Handout](handouts/cs340-lesson07-handout.pdf) |
| 8 | Thu Jan 28 | TCP and UDP; ports and connections | KR 2.1.3, 2.1.4, 3.1–3.3 | [Handout](handouts/cs340-lesson08-handout.pdf) |

## Problem sets

| Problem set | Released | Due | Materials |
|---|---|---|---|
| 1. Processes and System Calls | Thu Jan 14 | Mon Jan 25 | posted on release |

## Server project

| Milestone | Released | Due | Materials |
|---|---|---|---|
| 1. One Client, Then Many | Tue Jan 26 | Thu Feb 11 | posted on release |

## License

The handouts, slides, solution sheets and problem statements are licensed under [CC BY-SA 4.0](LICENSE). The code is licensed under the [MIT License](LICENSE-CODE).
