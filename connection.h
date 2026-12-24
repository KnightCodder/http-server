#include <string>
#include <vector>
#include <unordered_map>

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

struct Connection
{
    string readData;
    bool readClosed=false;
    Request request;
    int readState=ReadHeader; // 0:header 1:body
};