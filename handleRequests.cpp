#include "connection.h"
#include <sys/socket.h>
void requestHandler(int fd, Request*req)
{
    string message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 31\r\nConnection: close\r\n\r\n<html><body>Hello!</body></html>";
    send(fd,message.data(),message.size(),0);

}