#include "../csapp.h"

int main(int argc, char **argv)
{
    int clientfd;
    rio_t rio;
    char host, port;

    char buf[MAXLINE];
    // MAXLINE은 “buf가 담을 수 있는 한 줄 문자열의 최대 크기”
    // 인자값이 3개가 아니면 에러메시지 출력후 바로  종료 
 
    if (argc != 3) {
    fprintf(stderr, "usage: %s <host> <port>\n", argv[0]);
    exit(1);
}

    // argv 인자 1 
    host = argv[1];
    // argv 인자 2
    port = argv[2];

    // open_clinetfd로 커넥하고 파일디스크립트 정수값 받아오기 
    clientfd = Open_clientfd(host, port);

    // 소켓 정수값을 통해 읽어 오기 위해 rio_t 구조체 초기화 해줌 
    Rio_readinitb(&rio, clientfd);


    // NULL이 아닐때까지 터미널에 사용자가 친 문자열을 받아서 buf에 저장
    while(Fgets(buf, MAXLINE, stdin) != NULL) {
    
        // 버퍼와 클라이언트 파일디스크립터, 버퍼에 길이를 write로 전송함
        Rio_writen(clientfd, buf, strlen(buf));
        
        // rio 구조체에 저장된 fd(rio_fd)를 이용해 소켓에서 한 줄을 읽고, 읽은 데이터를 buf에 저장한다.
        Rio_readlineb(&rio, buf, MAXLINE);
        // 문자열을 화면에 출력
        Fputs(buf, stdout);
    }

    Close(clientfd);
    return 0;

    }

    // while이 끝날때 close
        // 사용자가 EOF를 입력했을 때 (ctrl + d)
        // 입력 중 에러가 났을 때



