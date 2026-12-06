#include "machine_config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <winsock2.h>
#define sockclose closesocket
#else
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <unistd.h>
#define SOCKET int
#define INVALID_SOCKET (-1)
#define sockclose close
#endif
static int request(unsigned port,const char *cmd,char *out,size_t cap){struct sockaddr_in a;SOCKET s=socket(AF_INET,SOCK_STREAM,0);int n;size_t used=0;if(s==INVALID_SOCKET)return 0;
#ifdef _WIN32
DWORD timeout=1000;
#else
struct timeval timeout={1,0};
#endif
setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,(const char*)&timeout,sizeof(timeout));setsockopt(s,SOL_SOCKET,SO_SNDTIMEO,(const char*)&timeout,sizeof(timeout));memset(&a,0,sizeof(a));a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);a.sin_port=htons((unsigned short)port);if(connect(s,(struct sockaddr*)&a,sizeof(a))||send(s,cmd,(int)strlen(cmd),0)!=(int)strlen(cmd)){sockclose(s);return 0;}while(used+1<cap){n=recv(s,out+used,1,0);if(n!=1)break;if(out[used++]=='\n')break;}sockclose(s);out[used]=0;return used&&out[used-1]=='\n';}
int direct_machine(const char *path,const char *verb){vm_machine_config_t c;char err[256],reply[256],name[128],cmd[256],fallback[1024];unsigned long pid;if(strcmp(verb,"status")&&strcmp(verb,"stop")){fprintf(stderr,"expected status or stop\n");return 1;}if(!vm_machine_config_load(path,&c,err,sizeof(err))){const char *home=getenv("USERPROFILE");if(!home)home=getenv("HOME");if(!home||strchr(path,'/')||strchr(path,'\\')||snprintf(fallback,sizeof(fallback),"%s/.vmmanager/machines/%s",home,path)>=(int)sizeof(fallback)||!vm_machine_config_load(fallback,&c,err,sizeof(err))){fprintf(stderr,"%s\n",err);return 1;}}if(!c.management_enabled){puts("Unknown: management disabled");return 2;}
#ifdef _WIN32
WSADATA w;if(WSAStartup(MAKEWORD(2,2),&w))return 1;
#endif
int rc=2;if(!request(c.management_port,"STATUS\n",reply,sizeof(reply))||sscanf(reply,"OK RUNNING %lu %127[^\n]",&pid,name)!=2||strcmp(name,c.name)){puts("Unknown: no matching management service");goto done;}if(!strcmp(verb,"status")){printf("Running: %s PID %lu port %u\n",name,pid,c.management_port);rc=0;}else{snprintf(cmd,sizeof(cmd),"STOP %s\n",c.name);if(request(c.management_port,cmd,reply,sizeof(reply))&&!strcmp(reply,"OK STOPPING\n")){puts("Stopping");rc=0;}else puts("Stop not acknowledged");}done:
#ifdef _WIN32
WSACleanup();
#endif
return rc;}
