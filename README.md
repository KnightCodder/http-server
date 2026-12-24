# about
[GitHub repo](https://github.com/KnightCodder/http-server)

This project is an implementation of **http server** in cpp using sockets and syscalls.
clients and server communicate over TCP protocol.

the goal of this server is to handle requests of multiple clients concurretly , parse their request and give appropriate response(currently gives a static response, which is this readme file).

# how to run
this project uses sockets and other linux syscalls. so it will only compile and run on linux.

replace you local ip address with ipaddress variable in server.cpp. you can port we you want to.

in terminal run: 
```
make
./server
```
now the server is running, to create client you can open http://ipaddress:port in your browser.
or you can also run `curl -v http://ipaddress:port` in another terminal.
make sure that client is on same local network as server(over same wifi).

# description
to handle multiple clients and multiple http requests and responses. the server uses epoll with pthreads. epoll so that cpu doesn't waste clock cycle on blocking operation, and worker threads to handle multiple recv and send parallelly.

first it creates a listening socket which accepts any incomming connection, it assigns individual connections their own socket. it also adds those sockets into epoll (initially for receiving(EPOLLIN)). it creates an additional thread which looks epoll events and push them into a job queue.
a job queue is a queue consisting of jobs(events) protected by mutex and used by multiple worker threads. the number of worker threads is defined in definition.h . those worker threads take an event starts working on it. there are two types of event reading and writing. the http server must support partial reads and partial writes , that is because there is no guarantee than data transfer will happen in one request it might take many.
because of this i needed to create a connectionTable which store connection data for different connections(keys are fd). a connection data consists of the readData(so that data keeps appending over many epoll events), and readState(readHeader or readBody). initially the data is treated as header data and we reach \r\n\r\n header has ended, so we first parse the header. then look for content-length which specificies number of bytes in body. we change the flag from readHeader to readBody, now data is treated as body and body is size is equal to content-length , the flag changes back to readHeader.
the connectionTable also consists of writeQueue, this queue consists of responses that are yet to be send.  we push our generated response into this queue if the only consists of this response that means there are no prior response to send first, we try to send the response generated directly is all data is sent than good. otherwise EPOLLOUT will take care of rest.
EPOLLOUT will tell if the socket is ready to send data, so we will try to send data as long as the queue gets emptied or the socket tells us to chill out via errno==EAGAIN, if that so than we stop. and at the end client has send all data than we stop epoll to give us EPOLLIN and if only queue is not empty we let epoll give us EPOLLOUT. if the there is no data to read and queue is empty that means the connection has ended and then we remove the connection from connection table and close the socket.

for shutdown when the server receives SIGINTR(ctrl+C) or SIGTERM the server closes the listening socket, waits for all threads to finish and then closes epoll. and return 0. currently i am relying on kernel to clean remaining sockets.

# future goals and current bugs
first of all this project is currently not polished. it has bugs like
- there is no limit on how large of a request a client could send.
- it does not check whether the request is correct or not.
- it doesn't closes connections correctly.
- error handling is not good.

so will working fixing these and also i have other future goals with this project
- it currently servers a static .html file, i want to make it so that it can do more.
- convert generateResponse functino in response.cpp into a router so that way i can host dynamic websites.
- there are so many concepts in http-server, i feel like that this is nothing rightnow, so in future i will make sure that this project correctly handles other features aswell.
- makefile and overall structure of this project is not that good, it works but not that good.

## convert readme.md into index.html
```
echo '<div class="markdown-body">' > before.html

echo '</div>' > after.html

pandoc README.md -o index.html --standalone --css="https://cdn.jsdelivr.net/npm/github-markdown-css@5.8.1/github-markdown-dark.min.css" --include-before-body=before.html --include-after-body=after.html
```