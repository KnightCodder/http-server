#include "connection.h"
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

Response generateResponse(Request*req)
{
    Response res;
    res.version="HTTP/1.1";

    int fd=open("index.html",O_RDONLY);
    if (fd==-1)
    {
        res.status_code=500;
        res.description="sorry";
        res.body="index.html didn't want to get opened";
    }
    else
    {
        struct stat st;
        fstat(fd,&st);
        res.body.resize(st.st_size);
        int n=read(fd,res.body.data(),st.st_size);
        
        close(fd);
        
        if (n==-1)
        {
            res.status_code=500;
            res.description="sorry";
            res.body="index.html didn't liked to get watched";
        }
        else
        {
            res.body.resize(n);
            res.status_code=200;
            res.description="OK";
        }
    }
    res.contentLength=res.body.size();
    res.headers["content-length"]=to_string(res.contentLength);
    res.headers["content-type"]="text/html; charset=utf-8";
    res.headers["connection"]="close";

    return res;
}

void stringify_response(Response*res,string*str)
{
    *(str)=res->version + " " + to_string(res->status_code) + " " + res->description + "\r\n";

    for (auto&[key,value]:res->headers)
    {
        *(str) += key + ": " + value + "\r\n";
    }
    *(str)+="\r\n";

    *(str) += res->body;
}
