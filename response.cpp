#include "connection.h"

Response generateResponse(Request*req)
{
    Response res;
    res.version = req->version;
    res.status_code=200;
    res.description="OK";
    res.contentLength=11;
    res.body="hello nigga";
    res.headers["content-length"]="11";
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
