// 클라이언트가 보낸 한 줄을 읽고, 그대로 다시 보내는 함수를 만든다
#include "../csapp.h"

void echo(int connfd)
{
    size_t n;
    char buf[MAXLINE];
    rio_t rio;

    Rio_readinitb(&rio, connfd); // 이거 뭐하는 함순데 
    // 서버가 Rio_readlineb(...)로 읽어서 buf에 저장

    // connfd 에서 글자 읽을건데 한글자씩 매번 read() 함수써서 시스템콜사용해서 os한테 달라고 하지말고 
    // 중간에 버퍼? 를 하나 두고 편하게 읽게 준비한다?
    
    while ((n = Rio_readlineb(&rio, buf, MAXLINE)) != 0) {
        printf("server received %d bytes\n", (int)n);
        Rio_writen(connfd, buf, n);
        // 서버가 Rio_writen(connfd, buf, n)으로 같은 내용을 다시 전송
    }
}
