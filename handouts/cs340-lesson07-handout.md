# Concurrent Processing Lesson 7 handout: Client–server and the socket API

Reading: Kurose and Ross, 9th edition 2.1 and 2.6.2, or 8th edition 2.1 and 2.7.2 (their code is Python; ours is C). *Beej's Guide to Network Programming*, chapters 5 and 6, has the C. Work with a partner on paper.

**Server Milestone 1 is released today** and is due Thu Feb 11.

## Warm-up (on your own, 3 minutes)

Two processes on the *same* machine can talk through a pipe. Why can't a browser on your laptop use a pipe to talk to a web server in another city? Name two things that it needs instead.

______________________________

## Words for today

- **Server:** a process that waits to be contacted. **Client:** the process that starts the conversation.
- **IP address:** says which machine. **Port:** a 16-bit number that says which program on that machine.
- **Socket:** one end of a conversation over the network. The program holds it as a file descriptor.
- **Listening socket:** only accepts connections. **Connected socket:** carries the bytes of one connection.
- **Network byte order:** the most significant byte first. RISC-V stores the *least* significant byte first.

## Part A: Setting up a conversation (pairs)

1. Fill in the calls that each side makes, in order. The server handles one client and goes back for the next. The client sends a request and then reads the reply. Choose from `accept`, `bind`, `close`, `connect`, `listen`, `read`, `socket`, `write`.

| | Server | Client |
|---|---|---|
| 1 | | |
| 2 | | |
| 3 | | |
| 4 | (repeat from here) | |
| 5 | | |
| 6 | | |
| 7 | | |

   Which of the server's calls can block for a long time? What is it waiting for in each?

   ______________________________

2. A server starts with descriptors 0, 1 and 2 open. It creates its listening socket. Clients A, B and C arrive in that order, and each connection is closed before the next `accept`.

   (a) What is the descriptor of the listening socket? ____ What does `accept` return for A? ____ For B? ____ For C? ____

   (b) While the server is serving B, how many sockets does it have open? ____ C has already called `connect`. What has happened to C?

   ______________________________

   (c) The server's author forgets `close(connfd)`. Now what does `accept` return for A, B and C? ____ ____ ____ What happens in the end?

   ______________________________

## Part B: Numbers and bytes (pairs)

1. Port 8080 is `0x1F90`. A program on a RISC-V machine stores it in a 16-bit variable at address `p`.

   (a) What byte is at `p`, and what byte is at `p+1`? ____ ____ What are they after `htons`? ____ ____

   (b) The program forgets `htons` when it calls `bind`. On which port does the server really listen? ________

2. A client makes three calls, `write(fd, "one\n", 4)`, `write(fd, "two\n", 4)` and `write(fd, "three\n", 6)`, and closes the connection. The server calls `read(connfd, buf, 100)` until it returns 0. Which of these can be the results of its reads? For each impossible one, say why.

| | Results of `read` | Possible? |
|---|---|---|
| (a) | 4, 4, 6, 0 | |
| (b) | 14, 0 | |
| (c) | 6, 4, 4, 0 | |
| (d) | 4, 4, 0 | |
| (e) | 3, 11, 0 | |

3. This loop is meant to be an **echo server**: it sends back whatever a client sends, until the client is done. Find three bugs. For each one, say what a client sees or what happens to the server.

```c
while (1) {
    int connfd = accept(listenfd, NULL, NULL);
    char buf[100];
    read(connfd, buf, sizeof buf);
    write(connfd, buf, sizeof buf);
}
```

   (1) ______________________________

   (2) ______________________________

   (3) ______________________________

## Exit ticket

1. A server that is talking to one client has two sockets. Which system call created each one, and what is each one for?
2. What was least clear today?
