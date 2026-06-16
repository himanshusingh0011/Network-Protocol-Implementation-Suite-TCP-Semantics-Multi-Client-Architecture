# Network Protocol Implementation Suite
### TCP Semantics & Multi-Client Architecture — Built from Scratch in C++

---

## Overview

This repository contains two independent but thematically linked networking projects, both implemented end-to-end in C++ from scratch:

1. **Reliable Transport over UDP** — TCP-like reliability (no loss, in-order delivery) built entirely at the application layer on top of UDP
2. **Multi-Client TCP Chat Server** — A concurrent chat system supporting 5+ simultaneous clients with private peer-to-peer routing

Together, they demonstrate deep understanding of transport-layer protocols, socket programming, concurrency, and reliability mechanisms at both the OS and application layer.

---

## Project 1 — Reliable Transport Protocol over UDP

### What it does

UDP gives you speed but no guarantees — packets can be lost, reordered, or duplicated. This project implements the core reliability mechanisms of TCP on top of UDP at the application layer:

- **No packet loss** — every dropped packet is detected and retransmitted
- **In-order delivery** — out-of-order segments are buffered and reordered before delivery
- **Sequence-number identification** — every packet carries a unique ID for tracking

### How it works

```
CLIENT                                SERVER
  |                                     |
  |── Assign sequence number ──────────>|
  |── Randomly drop packets (simulated) |
  |── Randomly reorder packets          |
  |                                     |── Buffer out-of-order segments
  |<── ACK (cumulative) ───────────────|── Deliver in-order on completion
  |                                     |
  |── Retransmit dropped packets ──────>|
  |                                     |── Final in-order delivery ✓
```

### Key Features

| Feature | Details |
|---|---|
| Packet Identifier | Unique sequence number per packet |
| Loss Simulation | Client randomly drops packets before sending |
| Reorder Simulation | Client shuffles packet order before sending |
| Receiver Buffer | Stores out-of-order segments, delivers when complete |
| Acknowledgement | Cumulative ACK — acknowledges all packets up to N |
| Retransmission | Resends any packet not acknowledged within timeout |
| Validation | Final delivery verified to be 100% in-order and loss-free |

### Demo Output

```
[SERVER] Listening on port 8080...
[SERVER] Client connected
[SERVER] Received packet #1
[SERVER] Received packet #3  ← out of order (buffered)
[SERVER] Received packet #5  ← out of order (buffered)
[SERVER] Retransmit request: packet #2, #4
[SERVER] Received packet #2
[SERVER] Received packet #4
[SERVER] All packets received. Delivering in order: 1 2 3 4 5 ✓

[CLIENT] ACK received for packet #1
[CLIENT] Retransmitting packet #2...
[CLIENT] All packets acknowledged. Transfer complete.
```

### Build & Run

```bash
# Compile
g++ -std=c++17 -o server server.cpp
g++ -std=c++17 -o client client.cpp

# Terminal 1 — Start server
./server

# Terminal 2 — Start client
./client 127.0.0.1 8080
```

---

## Project 2 — Multi-Client TCP Chat Server

### What it does

A concurrent TCP chat server that supports:

- **Part A** — Basic echo: client sends a message, server echoes it back
- **Part B** — Broadcast: message from any client is echoed to ALL connected clients (5+ simultaneous)
- **Part C** — Private chat: any two clients can communicate privately without other clients seeing their messages; multiple simultaneous private chats supported (6 clients, 3 concurrent chats)

### Architecture

```
                    ┌─────────────────────────────────┐
                    │           TCP SERVER             │
                    │                                  │
  Client 1 ────────│── Thread 1                       │
  Client 2 ────────│── Thread 2   [Client Registry]   │
  Client 3 ────────│── Thread 3   [Message Router]    │
  Client 4 ────────│── Thread 4   [Session Map]       │
  Client 5 ────────│── Thread 5                       │
  Client 6 ────────│── Thread 6                       │
                    └─────────────────────────────────┘
```

Each client gets its own thread. The message router decides:
- **Broadcast mode** → forward to all connected clients
- **Private mode** → forward only to the target client ID; invisible to everyone else

### Key Features

| Feature | Details |
|---|---|
| Concurrency | Thread-per-client, handles 6+ simultaneous connections |
| Echo (Part A) | Server echoes message back to sender |
| Broadcast (Part B) | Message delivered to all connected clients |
| Private Chat (Part C) | `@clientID message` routes only to target |
| Multi-session | 3+ private chats can run simultaneously without interference |
| Connection Tracking | Server prints a message on every connect/disconnect |

### Message Protocol

```
# Broadcast (Part B)
BROADCAST: Hello everyone!

# Private message to client with ID 3 (Part C)
@3 Hey, only you can see this
```

### Demo Output

```
[SERVER] Started. Listening on port 9090...

[SERVER] Client #1 connected (192.168.1.10)
[SERVER] Client #2 connected (192.168.1.11)
[SERVER] Client #3 connected (192.168.1.12)
[SERVER] Client #4 connected (192.168.1.13)
[SERVER] Client #5 connected (192.168.1.14)
[SERVER] Client #6 connected (192.168.1.15)

[SERVER] Message from Client #1: "BROADCAST: Hello all!"
[CLIENT #2] Echo received: "Hello all!"
[CLIENT #3] Echo received: "Hello all!"
... (all clients receive it)

[SERVER] Private session: Client #1 <-> Client #2
[SERVER] Private session: Client #3 <-> Client #4
[SERVER] Private session: Client #5 <-> Client #6
(3 simultaneous private chats — no cross-leakage)
```

### Build & Run

```bash
# Compile
g++ -std=c++17 -pthread -o server server.cpp
g++ -std=c++17 -o client client.cpp

# Terminal 1 — Start server
./server 9090

# Terminals 2-7 — Start 6 clients
./client 127.0.0.1 9090 client1
./client 127.0.0.1 9090 client2
# ... repeat for client3 through client6
```

---

## Tech Stack

- **Language** — C++17
- **Transport** — POSIX sockets (`sys/socket.h`, `netinet/in.h`)
- **Concurrency** — `pthread` / `std::thread`
- **Build** — `g++` with `-std=c++17 -pthread`
- **OS** — Linux / macOS

---

## What I Learned

- How TCP achieves reliable delivery — and how to replicate it from first principles
- The difference between cumulative and per-packet acknowledgement strategies
- How receiver-side buffering handles out-of-order segments before application delivery
- Thread-per-client concurrency and the tradeoffs vs. select/epoll for scale
- Private session routing — mapping client IDs to socket file descriptors and isolating message paths

---

## Repository Structure

```
├── udp-reliable/
│   ├── server.cpp        # UDP receiver with reorder buffer
│   ├── client.cpp        # UDP sender with loss/reorder simulation
│   └── README.md
├── tcp-chat/
│   ├── server.cpp        # Multi-threaded TCP chat server
│   ├── client.cpp        # TCP chat client
│   └── README.md
└── README.md             # This file
```

---

## Author

**Himanshu Singh**
B.Tech CSB — IIIT Delhi
[himanshu23243@iiitd.ac.in](mailto:himanshu23243@iiitd.ac.in)