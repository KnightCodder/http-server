#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <iostream>
using namespace std;

#define port 8080
#define ipaddress "192.168.0.103"
#define backlog 10

int main()
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family=AF_INET;
    addr.sin_port=htons(port);
    inet_pton(AF_INET, ipaddress, &addr.sin_addr);

    if (bind(fd,(sockaddr*)&addr, sizeof(addr))==-1)
    {
        perror("bind");
        exit(1);
    }

    if (listen(fd,backlog)==-1)
    {
        perror("listen");
        exit(1);
    }

    sockaddr_in paddr;
    socklen_t paddrlen=sizeof(paddr);

    int fd1 = accept4(fd,(sockaddr*)&paddr,&paddrlen,0);

    if (fd1<0)
    {
        perror("accept");
    }

    int size=1000;
    char buf[size];
    buf[0]=0;

    int r = recv(fd1,buf,size,0);
    if (r==0)
    {
        cout << "shutdown\n";
    }
    else if (r<0)
    {
        cout << "fuck\n";
    }
    else
    {
        cout << "message: ";
        for (int i = 0; i < size; i++)
        {
            if (buf[i]==0)break;
            cout << buf[i];
        }
        cout << "\n";
    }

    return 0;
}