#include <string>
#include <unordered_map>
#include <queue>

using namespace std;

#define ReadHeader 0
#define ReadBody 1

struct Request
{
    string method;
    string path;
    string version;
    unordered_map<string,string>headers;
    int contentLength=0;
    string body;
    
    void clear()
    {
        method.clear();
        path.clear();
        version.clear();
        headers.clear();
        contentLength=0;
        body.clear();
    }
};

struct Response
{
    string version;
    int status_code;
    string description;
    unordered_map<string,string>headers;
    int contentLength=0;
    string body;
};

struct Connection
{
    string readData;
    bool readClosed=false;
    Request request;
    int readState=ReadHeader; // 0:header 1:body

    queue<pair<int,string>> writeQueue; // number of bytes sent , response
};