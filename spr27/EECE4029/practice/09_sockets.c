/* 09_sockets.c - TCP echo server and client.
 *
 * Trains the catalog item "Unix system programming ... networking".
 * Reading: Beej's Guide to Network Programming (beej.us/guide/bgnet), Silberschatz 3.8,
 *          man 2 socket / bind / listen / accept / connect, man 3 getaddrinfo.
 *
 * Build & test:  make 09_sockets && ./09_sockets
 *
 * Protocol: the client connects, sends its whole message, then calls shutdown(SHUT_WR)
 * to signal end-of-message. The server echoes every byte back until it reads EOF, then
 * closes the connection. The client reads until EOF.
 * The #1 networking bug: assuming one send()/recv() moves the whole message. It may not!
 *
 * NOTE: written without a C compiler on the author's machine; first build in your VM is the real check.
 */
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include "check.h"

/* Create a TCP socket listening on 127.0.0.1 at an OS-chosen port (bind to port 0).
 * Store the chosen port (host byte order) in *port using getsockname(). Return the
 * listening fd, or -1 on error. Set SO_REUSEADDR (why?). */
int start_echo_server(unsigned short *port)
{
    /* TODO */
    (void)port;
    return -1;
}

/* Accept `clients` connections one after another; for each, echo until EOF, close it.
 * Return 0 on success, -1 on error. */
int serve_clients(int listen_fd, int clients)
{
    /* TODO: accept; loop { n = recv; if n == 0 break; send ALL n bytes (loop!) }; close */
    (void)listen_fd; (void)clients;
    return -1;
}

/* Connect to 127.0.0.1:port, send msg[0..len-1] completely, shutdown(SHUT_WR),
 * then read the echo into reply (capacity cap) until EOF.
 * Return the number of bytes received, or -1 on error. */
long echo_client(unsigned short port, const char *msg, size_t len, char *reply, size_t cap)
{
    /* TODO */
    (void)port; (void)msg; (void)len; (void)reply; (void)cap;
    return -1;
}

/* ======================= tests - do not edit below ======================= */

struct srv_arg { int fd; int clients; int rc; };

static void *server_thread(void *p)
{
    struct srv_arg *a = p;
    a->rc = serve_clients(a->fd, a->clients);
    return NULL;
}

int main(void)
{
    unsigned short port = 0;
    int lfd = start_echo_server(&port);
    CHECK(lfd >= 0 && port != 0, "server listening on an OS-chosen port");
    if (lfd < 0) return check_summary("09_sockets");

    struct srv_arg arg = { lfd, 2, -1 };
    pthread_t th;
    pthread_create(&th, NULL, server_thread, &arg);

    char reply[300000];
    long n = echo_client(port, "hello", 5, reply, sizeof reply);
    CHECK(n == 5 && memcmp(reply, "hello", 5) == 0, "short message echoed");

    /* 128 KiB usually forces partial send/recv. If this test HANGS, you have found the classic
     * echo deadlock: the client is blocked in send() (not reading yet) while the server is
     * blocked in send() because the client's receive buffer is full. Fixes to think about:
     * a reader thread in the client, or poll()/select() to read while still sending. */
    size_t big = 128 * 1024;
    char *msg = malloc(big);
    for (size_t i = 0; i < big; i++) msg[i] = (char)('a' + i % 26);
    n = echo_client(port, msg, big, reply, sizeof reply);
    CHECK(n == (long)big && memcmp(reply, msg, big) == 0, "128 KiB message echoed intact");
    free(msg);

    pthread_join(th, NULL);
    CHECK(arg.rc == 0, "server handled both clients and returned 0");
    close(lfd);
    return check_summary("09_sockets");
}
