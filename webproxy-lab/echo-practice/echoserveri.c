#include "../csapp.h"

void echo(int connfd);

int main(int argc, char **argv) 
// 실행할때 ./echoserver 8000 이런식으로 하는데 arc는 두개의 인자값의 개수 ex)2개, argc는 인자값을 말함 argv[0] == echoserver, argv[1] == 8000
{
    int listenfd, connfd;
    // listen 상태에서 받는 listenfd 
    socklen_t clientlen;
    struct sockaddr_storage clientaddr;
    char hostname[MAXLINE], port[MAXLINE];

    if (argc != 2) {
        fprintf(stderr, "usage: %s <port>\n", argv[0]);
        exit(1);
    }

    listenfd = Open_listenfd(argv[1]);

    while (1) {
        clientlen = sizeof(clientaddr);
        connfd = Accept(listenfd, (SA *)&clientaddr, &clientlen); // Accept() 

        Getnameinfo((SA *)&clientaddr, clientlen,
                    hostname, MAXLINE,
                    port, MAXLINE, 0);
        printf("Accepted connection from (%s, %s)\n", hostname, port);

        echo(connfd);
        Close(connfd);
    }

    return 0;
}

// stenfd에는 정수값이 들어갈텐데 이것도 커널 os가 무작위의 수를 주는거야? 그러면 listenfd상태에서 accept해서 connfd를 만든다 하면 총 두번의 랜덤숫자를 os는 부여하는거야?
// 네 말대로 "OS가 두 번 fd를 준다"는 건 맞습니다, 하지만 랜덤이 아닌
// 커널이 관리하는 소켓 핸들 번호"라고 보는 게 정확합니다.