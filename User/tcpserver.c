#include "lwip/init.h"
#include "lwip/tcp.h"
#include "lwip/err.h"
#include "lwip/ip.h"
#include "lwip/netif.h"
#include "netif/etharp.h"
#include "lwip/pbuf.h"
#include <stdio.h>
#include <string.h>
#include "tcpserver.h"

#define TCP_SERVER_PORT 12345

static struct tcp_pcb *server_pcb = NULL;
struct tcp_pcb *client_pcb = NULL;

static void server_err(void *arg, err_t err)
{
	printf("server error! closed by core!!\n");
	client_pcb = NULL;
}


static err_t server_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
    if (p != NULL)
    {
        
        tcp_recved(tpcb, p->tot_len);

        
        for (int i = 0; i < p->tot_len; i++) {
					printf("%02x ", ((unsigned char*)p->payload)[i]);
				}

        
        pbuf_free(p);
    }
    else
    {
        
        tcp_close(tpcb);
    }

    return ERR_OK;
}

void client_send(uint8_t *data,size_t len)
{
		if (client_pcb != NULL) {
						__disable_irq();
						err_t err = tcp_write(client_pcb, data, len, 1);
						if (err != ERR_OK) {
								printf("Failed to send data: %d\n", err);
						} 
						else 
						{
								tcp_output(client_pcb);  
							  __enable_irq();
						}
				}
}

static err_t server_accept(void *arg, struct tcp_pcb *newpcb, err_t err)
{
    printf("New client connected!\n");
	  client_pcb = newpcb;


	   tcp_recv(client_pcb, server_recv);

	
	   tcp_err(client_pcb, server_err);


    return ERR_OK;
}

void TCP_Server_Init(void)
{
    err_t err;
    server_pcb = tcp_new();
    err = tcp_bind(server_pcb, IP_ADDR_ANY, TCP_SERVER_PORT);
    if (err != ERR_OK)
    {
        printf("TCP bind failed\n");
        return;
    }

		
    server_pcb = tcp_listen(server_pcb);
    tcp_accept(server_pcb, server_accept);

    printf("TCP server started, waiting for clients...\n");
}
