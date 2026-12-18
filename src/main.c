#include <arpa/inet.h>
#include <netinet/in.h>
#include <linux/netfilter.h>
#include <libnetfilter_queue/libnetfilter_queue.h>
#include <sys/socket.h>
#include <signal.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/*
static volatile sig_atomic_t running = 1;
*/

/*
static void on_signal(int sig) {
}
*/

/* static const char *proto_name(uint8_t proto)
{
}
*/

/* Callback func : the library calls it once for every packet that arrives in queue 0. It's where Maskon's actual work happens. */
static int on_packet(struct nfq_q_handle *qh, struct nfgenmsg *nfmsg,
                     struct nfq_data *nfa, void *data)
{
    (void)qh;
    (void)nfmsg;
    (void)nfa;
    (void)data;
    return 0;

}


int main(void)
{
    /* Opens the connection between Maskon and the kernel, and keeps its address in handle so it can be used it in the next calls. */
    /* "handle" is a pointer that stores the memory address of a struct of type struct nfq_handle which nfq_open() just created. */

    struct nfq_handle *handle = nfq_open(); /*Remembers the connexion to Netfilter*/

    if (handle == NULL)
    {
        fprintf(stderr, "Can't establish the connexion\n");
        return 1;
    }
    
    struct nfq_q_handle *q_handle = nfq_create_queue(handle, 0, on_packet, NULL); /*I'm the one handling queue 0*/

    if (q_handle == NULL)
    {
        fprintf(stderr, "Maskon couldn't get queue 0 (not root, or queue already in use)\n");
        nfq_close(handle);
        return 1;

    }

    /* The nfq_set_mode func sends a configuration message to the kernel, through the netlink connexion, 
       saying how much of each packet it wants for queue 0. The if condition is handling that answer*/

    /* NFQNL_COPY_PACKET:  The packet's actual bytes */

    if (nfq_set_mode(q_handle, NFQNL_COPY_PACKET, 0xffff) < 0)
    {
        fprintf(stderr, "Maskon couldn't reach the kernel or get an answer from it\n");
        nfq_destroy_queue(q_handle);
        nfq_close(handle);
        return 1;
    }

    printf("Maskon is listening...\n");
    nfq_destroy_queue(q_handle);
    nfq_close(handle);
    return 0;

}