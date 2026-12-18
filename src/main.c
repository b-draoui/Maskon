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
    (void)nfmsg;
    (void)data;

    struct nfqnl_msg_packet_hdr *packet_header = nfq_get_msg_packet_hdr(nfa);

    if (packet_header == NULL){
        return -1;
    }

    uint32_t id = ntohl(packet_header->packet_id);

    return nfq_set_verdict(qh, id, NF_ACCEPT, 0, NULL);

}


int main(void)
{
    /*nfq_open() opens a connection to the kernel. To keep track of it, it creates a struct of type struct nfq_handle in memory and 
    fills its fields with the connection's details (the netlink socket, the list of queues). It returns the address of that struct, 
    which we store in the pointer handle. We then pass handle to the other nfq_ functions so they all work on the same connection.*/

    struct nfq_handle *handle = nfq_open();

    if (handle == NULL)
    {
        fprintf(stderr, "Can't establish the connection\n");
        return 1;
    }
    
    struct nfq_q_handle *q_handle = nfq_create_queue(handle, 0, on_packet, NULL); /*I'm the one handling queue 0*/

    if (q_handle == NULL)
    {
        fprintf(stderr, "Maskon couldn't get queue 0 (not root, or queue already in use)\n");
        nfq_close(handle);
        return 1;

    }

    /* The nfq_set_mode func sends a configuration message to the kernel, through the netlink connection, 
       saying how much of each packet it wants for queue 0. The if condition is handling that answer

       NFQNL_COPY_PACKET:  The packet's actual bytes 

    */

    if (nfq_set_mode(q_handle, NFQNL_COPY_PACKET, 0xffff) < 0)
    {
        fprintf(stderr, "Maskon couldn't reach the kernel or get an answer from it\n");
        nfq_destroy_queue(q_handle);
        nfq_close(handle);
        return 1;
    }

    printf("Maskon is listening...\n");

    int fd = nfq_fd(handle);
    char buf[65536];

    while (1) {

        ssize_t received_bytes = recv(fd, buf, sizeof(buf), 0);

        if (received_bytes >= 0) {
            int result = nfq_handle_packet(handle, buf, (int)received_bytes);
            if (result < 0) {
                fprintf(stderr, "warning: couldn't handle a message\n");
            }
        } else {
            fprintf(stderr, "Error receiving packet: %s\n", strerror(errno));
            break;
        }
    }




    nfq_destroy_queue(q_handle);
    nfq_close(handle);
    return 0;

}