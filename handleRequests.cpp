#include "connection.h"
#include <sys/socket.h>

extern Response generateResponse(Request*req);
extern void stringify_response(Response*res,string*str);
extern unordered_map<int,Connection> ConnectionTable;

void requestHandler(int fd, Request*req)
{
    Response res=generateResponse(req);
    string str;
    stringify_response(&res,&str);
    ConnectionTable[fd].writeQueue.push(make_pair(0,str));
}