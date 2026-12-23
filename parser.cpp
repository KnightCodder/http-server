#include "connection.h"
#include <iostream>
string f(string*str, int*i, int n)
{
    string ans="";
    while ((*i)<n and ((*str)[*i]==' ' or (*str)[*i]=='\t'))
    {
        (*i)++;
    }
    while ((*i)<n)
    {
        if ((*str)[*i]=='\r' or (*str)[*i]==':' or (*str)[*i]==' ' or (*str)[*i]=='\t')
        {
            break;
        }
        ans+=(*str)[(*i)++];
    }
    return ans;
}

void lowercase(string&str)
{
    for (auto &c: str)
    {
        if (c>='A' and c<='Z') c-='A'-'a';
    }
}

void parseHeader(string*data,Request*req)
{
    // cout << "you reached the parser"<<endl;
    int n=data->size();
    int i=0;
    req->method=f(data,&i,n);
    req->path=f(data,&i,n);
    req->version=f(data,&i,n);
    
    while (i<n)
    {
        if ((*data)[i]=='\r') i+=2;
        else
        {
            string key = f(data,&i,n);
            lowercase(key);
            f(data,&i,n);//removing :
            i++;
            string value="";
            while (i<n and (*data)[i]!='\r' and (*data)[i]!='\n')
            {
                value += f(data,&i,n);
                value += " ";
                i++;
            }
            req->headers[key]=value;
        }
    }
    if (req->headers.find("content-length")!=req->headers.end())
    {
        try
        {
            req->contentLength = stoi(req->headers["content-length"]);
        }
        catch(const std::exception& e)
        {
            req->contentLength=0;
        }
        
    }
    // cout << "you exited the parser"<<endl;
}