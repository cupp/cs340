# Concurrent Processing Lesson 8 handout: TCP and UDP; ports and connections

Reading: Kurose and Ross 2.1.3, 2.1.4 and 3.1 to 3.3 (the same sections in the 9th and 8th editions). Work with a partner on paper. Talk through each step before you write it down.

## Warm-up (on your own, 3 minutes)

You ask a friend across a noisy room, "What time is it?", and hear nothing back. List the things that might have happened. What would you do next?

______________________________

## Words for today

- **TCP:** a *connection* that carries a stream of bytes, all of them, in order. Its sockets are `SOCK_STREAM`.
- **UDP:** separate messages, called *datagrams*. Each arrives whole or not at all, perhaps late, perhaps out of order. There is no connection. Its sockets are `SOCK_DGRAM`.
- **Round-trip time (RTT):** the time for a message to get there and an answer to come back.
- **Ephemeral port:** a port that the kernel picks for a client. Linux normally uses 32768 to 60999.
- **Demultiplexing:** how the kernel decides which socket gets the data that arrives.

## Part A: Two services (pairs)

1. A program sends `"red"`, then `"green"`, then `"blue"`, in three calls. Everything arrives, in order, before the receiver's first call. What does each call to `recv` return?

| | `recv` with a 100-byte buffer | `recv` with a 4-byte buffer |
|---|---|---|
| TCP | | |
| UDP | | |

2. Would you use TCP or UDP? Give the reason.

| Program | TCP or UDP? | Why? |
|---|---|---|
| (a) downloading a 2 GB file | | |
| (b) looking up one name: a short question and a short answer | | |
| (c) the sound of a live phone call | | |
| (d) moving money between bank accounts | | |

3. A client sends a short question and gets a short answer. The RTT is 50 ms, and the server answers at once. TCP needs one round trip to set up the connection before the question can be sent.

   (a) How long until the answer arrives with UDP? ____ With TCP? ____

   (b) The question is lost on the way. With UDP, who has to notice, and how? With TCP?

   ______________________________

   (c) No program is using that port on the server. What does the client learn from TCP's `connect`? From UDP's `sendto`?

   ______________________________

## Part B: Whose data is this? (pairs)

1. A server with IP address 10.0.0.5 has these sockets:

| Descriptor | Kind | Local port | Remote address |
|---|---|---|---|
| 3 | TCP, listening | 80 | -- |
| 4 | TCP, connected | 80 | 10.0.0.9, port 50001 |
| 5 | TCP, connected | 80 | 10.0.0.9, port 50002 |
| 6 | TCP, connected | 80 | 10.0.0.7, port 50001 |
| 7 | UDP | 53 | -- |

   Which descriptor gets each arrival, or what happens instead?

| | Arrival | From | To port | Goes to |
|---|---|---|---|---|
| (a) | TCP data | 10.0.0.9, port 50002 | 80 | |
| (b) | TCP data | 10.0.0.7, port 50001 | 80 | |
| (c) | TCP request to connect | 10.0.0.7, port 50002 | 80 | |
| (d) | UDP datagram | 10.0.0.9, port 50001 | 53 | |
| (e) | UDP datagram | 10.0.0.7, port 4000 | 53 | |
| (f) | TCP data | 10.0.0.8, port 50001 | 80 | |

2. Here is what `ss -tnap` printed on a machine running an *iterative* echo server and its clients.

```
State  Recv-Q Send-Q Local Address:Port  Peer Address:Port Process
LISTEN 1      10           0.0.0.0:8080       0.0.0.0:*    "echo_server",fd=3
ESTAB  0      0          127.0.0.1:8080     127.0.0.1:43054
ESTAB  0      0          127.0.0.1:8080     127.0.0.1:43044 "echo_server",fd=4
ESTAB  0      0          127.0.0.1:43044    127.0.0.1:8080  "nc",fd=3
ESTAB  0      0          127.0.0.1:43054    127.0.0.1:8080  "nc",fd=3
```

   (a) How many connections are there? ____ Why does each one appear on two lines?

   ______________________________

   (b) One of the server's ends has no process. Why? Which client is waiting? ________

3. One client machine, with one IP address, opens as many connections as it can to port 80 of one server.

   (a) About how many can it have at once, using the usual ephemeral ports? ________

   (b) How many ports does the server use for them? ____ What will the *server's process* run out of?

   ______________________________

## Exit ticket

1. Two tabs in one browser are connected to port 80 of the same server. How does the server's kernel know which connection an arriving segment belongs to?
2. What was least clear today?
