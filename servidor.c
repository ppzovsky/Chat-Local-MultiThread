#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h> 
#include <ws2tcpip.h>
#include <pthread.h> 

#define PORTA 20032
#define ERRO SOCKET_ERROR
#define TAMMAX 250

struct ThreadData {
    SOCKET socket_fd;
};

void cleanup_winsock(SOCKET sock) {
    if (sock != INVALID_SOCKET) {
        closesocket(sock);
    }
    WSACleanup();
    exit(0);
}

void print_winsock_error(const char *function) {
    fprintf(stderr, "%s falhou. Erro: %d\n", function, WSAGetLastError());
}

void *receive_messages(void *arg) {
    struct ThreadData *data = (struct ThreadData *)arg;
    SOCKET newSock = data->socket_fd;
    char msgbuffer[TAMMAX];
    int bytes_received;

    while (1) {
        memset(msgbuffer, 0, TAMMAX);

        bytes_received = recv(newSock, msgbuffer, TAMMAX - 1, 0);

        if (bytes_received > 0) {
            msgbuffer[bytes_received] = '\0';
            fprintf(stdout, "\n[CLIENTE]: %s", msgbuffer);
            
            printf("Sua Mensagem: ");
            fflush(stdout); 
        } else if (bytes_received == 0) {
            fprintf(stdout, "\n[INFO] Cliente desconectou.\n");
            break;
        } else {
            print_winsock_error("Recv Error");
            break;
        }
    }

    closesocket(newSock);
    free(data); 
    pthread_exit(NULL);
}

int main ()
{
    WSADATA wsaData;
    struct sockaddr_in network, local;
    SOCKET sock, newSock; 
    int resp, strucsize;
    pthread_t recv_thread;
    char msg[TAMMAX];

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        print_winsock_error("WSAStartup");
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        print_winsock_error("Socket");
        cleanup_winsock(INVALID_SOCKET);
    }

    memset((char *)&local, 0, sizeof(local));
    local.sin_family = AF_INET;
    local.sin_port = htons(PORTA);
    local.sin_addr.s_addr = INADDR_ANY;

    strucsize = sizeof(local); 
    resp = bind(sock, (struct sockaddr *)&local, strucsize);

    if (resp == ERRO) {
        fprintf(stderr, "Bind falhou. Erro: %d\n", WSAGetLastError());
        cleanup_winsock(sock);
    }

    listen(sock, 5);
    fprintf(stdout, "Servidor escutando na porta %d...\n", PORTA);

    strucsize = sizeof(network);
    newSock = accept(sock, (struct sockaddr *)&network, &strucsize);

    if (newSock == INVALID_SOCKET) {
        fprintf(stderr, "Accept falhou. Erro: %d\n", WSAGetLastError());
        cleanup_winsock(sock);
    }

    fprintf(stdout, "[INFO] Conectado com sucesso em: %s\n", inet_ntoa(network.sin_addr));

    struct ThreadData *data = (struct ThreadData *)malloc(sizeof(struct ThreadData));
    if (data == NULL) {
        perror("Falha ao alocar memória");
        closesocket(newSock);
        cleanup_winsock(sock);
    }
    data->socket_fd = newSock;

    if (pthread_create(&recv_thread, NULL, receive_messages, (void *)data) != 0) {
        perror("Falha ao criar thread de recebimento");
        closesocket(newSock);
        free(data);
        cleanup_winsock(sock);
    }

    while (1) {
        printf("[SERVIDOR]: ");
        if (fgets(msg, TAMMAX, stdin) == NULL) {
            break;
        }

        if (strcmp(msg, "exit\n") == 0) {
            fprintf(stdout, "[INFO] Encerrando conexao.\n");
            break;
        }

        if (send(newSock, msg, strlen(msg) + 1, 0) == ERRO) {
            print_winsock_error("Send Error");
            break;
        }
    }

    closesocket(newSock);
    pthread_cancel(recv_thread); 
    pthread_join(recv_thread, NULL);
    closesocket(sock);
    WSACleanup();

    fprintf(stdout, "[INFO] Servidor encerrado.\n");
    return 0;
}