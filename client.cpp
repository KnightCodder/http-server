#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <iostream>

#define port 8080
#define ipaddress "192.168.0.103"
using namespace std;


int main()
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family=AF_INET;
    addr.sin_port=htons(port);
    inet_pton(AF_INET, ipaddress, &addr.sin_addr);

    if (connect(fd,(sockaddr*)&addr, sizeof(addr))==-1)
    {
        perror("connect");
        exit(1);
    }

    string message = "please work";
    send(fd,message.c_str(),message.length(),0);

    return 0;
}