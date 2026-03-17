#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8181

int main() {
    WSADATA wsa;
    SOCKET s, c;
    int addrlen;
    struct sockaddr_in srv, cli;
    char buf[512];
    char *data;

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return -1;
    }

    addrlen = sizeof(cli);
    memset(&srv, 0, sizeof(srv));
    memset(&cli, 0, sizeof(cli));

    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        printf("socket()\n");
        WSACleanup();
        return -1;
    }

    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = INADDR_ANY;
    srv.sin_port = htons(PORT);

    if (bind(s, (struct sockaddr *)&srv, sizeof(srv)) == SOCKET_ERROR) {
        printf("bind()\n");
        closesocket(s);
        WSACleanup();
        return -1;
    }

    if (listen(s, 5) == SOCKET_ERROR) {
        printf("listen()\n");
        closesocket(s);
        WSACleanup();
        return -1;
    }

    printf("Listening on 0.0.0.0:%d\n", PORT);

    c = accept(s, (struct sockaddr *)&cli, &addrlen);
    if (c == INVALID_SOCKET) {
        printf("accept()\n");
        closesocket(s);
        WSACleanup();
        return -1;
    }

    printf("Client connected\n");

    recv(c, buf, 511, 0);

    data = "httpd v1/0\n";
    send(c, data, (int)strlen(data), 0);

    closesocket(c);
    closesocket(s);
    WSACleanup();

    return 0;
}