# CS 340 (Concurrent Processing)

Course materials for CS 340 at Pepperdine University, Spring 2027.

The main text is [*Operating Systems: Three Easy Pieces*](https://pages.cs.wisc.edu/~remzi/OSTEP/) (OSTEP), which is free online. KR is Kurose and Ross, *Computer Networking: A Top-Down Approach* (9e and 8e are the 9th and 8th editions; a section with no label is the same in both). [*Beej's Guide to Network Programming*](https://beej.us/guide/bgnet/) is a free companion for the server project.

## Lessons

Handouts are given out on paper in class. A PDF of each one is added after class, with the slides, solutions and demo code.

| Lesson | Date | Topic | Reading | Materials |
|---|---|---|---|---|
| 1 | Mon Jan 11 | The process abstraction | OSTEP 4 | posted after class |
| 2 | Tue Jan 12 | Process API: `fork`, `exec` and `wait` | OSTEP 5 | posted after class |
| 3 | Thu Jan 14 | File descriptors, pipes and signals | OSTEP 5 | posted after class |
| 4 | Tue Jan 19 | System calls and traps | OSTEP 6, through 6.2 | posted after class |
| 5 | Thu Jan 21 | Context switches and timer interrupts | OSTEP 6, from 6.3 to the end | posted after class |
| 6 | Mon Jan 25 | Tool lab: `gdb`, `make` and `strace` | none | [lab files](code/cs340-lesson06-lab) |
| 7 | Tue Jan 26 | Client–server and the socket API | KR 2.1; 2.6.2 (9e) or 2.7.2 (8e) | posted after class |
| 8 | Thu Jan 28 | TCP and UDP; ports and connections | KR 2.1.3, 2.1.4, 3.1–3.3 | posted after class |
| 9 | Mon Feb 1 | DNS | KR 2.4 | posted after class |
| 10 | Tue Feb 2 | HTTP and the iterative server | KR 2.2.1–2.2.3 | posted after class |
| 11 | Thu Feb 4 | The fork-per-connection server | none | posted after class |
| 12 | Mon Feb 8 | Threads and interleavings | OSTEP 26 | posted after class |
| 13 | Tue Feb 9 | The pthread API | OSTEP 27.1–27.3, 27.5 | posted after class |
| 14 | Thu Feb 11 | Locks and mutual exclusion | OSTEP 28.1–28.6 | posted after class |
| 15 | Mon Feb 15 | Implementing locks | OSTEP 28.7–28.16 | posted after class |
| 16 | Tue Feb 16 | Lock-based data structures | OSTEP 29 | posted after class |
| 17 | Thu Feb 18 | The thread-per-connection server | none | posted after class |
| 18 | Tue Feb 23 | Condition variables | OSTEP 30.1 | posted after class |
| 19 | Thu Feb 25 | Producer–consumer with condition variables | OSTEP 30.2–30.3 | posted after class |
| 20 | Mon Mar 8 | Semaphores | OSTEP 31.1 | posted after class |
| 21 | Tue Mar 9 | Semaphores as locks and for ordering | OSTEP 31.2, 31.3, 31.7 | posted after class |
| 22 | Thu Mar 11 | The bounded buffer with semaphores | OSTEP 31.4 | posted after class |
| 23 | Mon Mar 15 | Readers and writers | OSTEP 31.5 | posted after class |
| 24 | Tue Mar 16 | Philosophers and barriers | OSTEP 31.6 | posted after class |
| 25 | Thu Mar 18 | Implementing semaphores | OSTEP 31.8 | posted after class |
| 26 | Mon Mar 22 | The thread-pool server | none | posted after class |
| 27 | Tue Mar 23 | Atomicity and order violations | OSTEP 32.1–32.2 | posted after class |
| 28 | Thu Mar 25 | Deadlock | OSTEP 32.3 | posted after class |
| 29 | Mon Mar 29 | Tools that find bugs | none | posted after class |
| 30 | Tue Mar 30 | Events, with `select` and `poll` | OSTEP 33.1–33.5 | posted after class |
| 31 | Thu Apr 1 | epoll and non-blocking I/O | OSTEP 33.6–33.9 | posted after class |
| 32 | Mon Apr 5 | The event-driven server | none | posted after class |
| 33 | Thu Apr 8 | Benchmark lab: five servers | none | posted after class |
| 34 | Mon Apr 12 | Reliable data transfer: the problem and state machines | KR 3.4, up to rdt2.0 in 3.4.1 | posted after class |
| 35 | Tue Apr 13 | Stop-and-wait | KR 3.4.1, from rdt2.1 on; 3.4.2 | posted after class |
| 36 | Thu Apr 15 | Go-back-N | KR 3.4.3 | posted after class |
| 37 | Mon Apr 19 | Selective repeat, and how TCP does it | KR 3.4.4, 3.5.4 | posted after class |
| 38 | Tue Apr 20 | Project demos | none | posted after class |
| 39 | Thu Apr 22 | Final review, and a look at Operating Systems | none | posted after class |

## Problem sets

| Problem set | Released | Due | Materials |
|---|---|---|---|
| 1. Processes and System Calls | Thu Jan 14 | Mon Jan 25 | posted on release |
| 2. Sockets, DNS, Threads and Locks | Tue Feb 2 | Tue Feb 16 | posted on release |
| 3. Semaphores: Invariants and Classic Problems | Thu Feb 25 | Mon Mar 22 | posted on release |
| 4. Concurrency Bugs and Code Review | Tue Mar 23 | Mon Apr 5 | posted on release |
| 5. Events and Reliable Data Transfer | Mon Apr 5 | Thu Apr 22 | posted on release |

## Server project

| Milestone | Released | Due | Materials |
|---|---|---|---|
| 1. One Client, Then Many | Tue Jan 26 | Thu Feb 11 | posted on release |
| 2. A Thread for Each Client | Thu Feb 18 | Thu Feb 25 | posted on release |
| 3. A Thread Pool | Thu Mar 18 | Thu Apr 1 | posted on release |
| 4. One Thread for Everybody | Mon Apr 5 | Thu Apr 15 | posted on release |

## License

The handouts, slides, solution sheets and problem statements are licensed under [CC BY-SA 4.0](LICENSE). The code is licensed under the [MIT License](LICENSE-CODE).
