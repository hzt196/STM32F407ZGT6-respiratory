#ifndef __TCPSERVER_H_
#define __TCPSERVER_H_

#include "lwip/tcp.h"

extern  void TCP_Server_Init(void);
extern  void client_send(uint8_t *data,size_t len);
extern  struct tcp_pcb *client_pcb;
#endif

