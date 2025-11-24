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
    SOCKET sock = data->socket_fd;
    char msgbuffer[TAMMAX];
    int bytes_received;

    while (1) {
        memset(msgbuffer, 0, TAMMAX);

        bytes_received = recv(sock, msgbuffer, TAMMAX - 1, 0);

        if (bytes_received > 0) {
            msgbuffer[bytes_received] = '\0';
            fprintf(stdout, "\n[SERVIDOR]: %s", msgbuffer);
            
            printf("[CLIENTE]: ");
            fflush(stdout); 
        } else if (bytes_received == 0) {
            fprintf(stdout, "\n[INFO] Servidor desconectou.\n");
            break;
        } else {
            print_winsock_error("Recv Error");
            break;
        }
    }

    closesocket(sock);
    free(data); 
    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    WSADATA wsaData;
    struct sockaddr_in network;
    SOCKET sock;
    int resp;
    pthread_t recv_thread; 

    char msg[TAMMAX];

    if (argc < 2) {
        printf("Use %s <host>\n\n", argv[0]);
        exit(0);
    }

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        print_winsock_error("WSAStartup");
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        print_winsock_error("Socket");
        cleanup_winsock(INVALID_SOCKET);
    }

    memset((char *)&network, 0, sizeof(network));
    network.sin_family = AF_INET;
    network.sin_port = htons(PORTA);
    network.sin_addr.s_addr = inet_addr(argv[1]);

    if (network.sin_addr.s_addr == INADDR_NONE) {
        fprintf(stderr, "Endereço IP inválido.\n");
        cleanup_winsock(sock);
    }

    resp = connect(sock, (struct sockaddr *)&network, sizeof(network));
    if (resp == ERRO) {
        print_winsock_error("Connect");
        cleanup_winsock(sock);
    }

    fprintf(stdout, "[INFO] Conectado em %s\n", argv[1]);

    struct ThreadData *data = (struct ThreadData *)malloc(sizeof(struct ThreadData));
    if (data == NULL) {
        perror("Falha ao alocar memória");
        cleanup_winsock(sock);
    }
    data->socket_fd = sock;

    if (pthread_create(&recv_thread, NULL, receive_messages, (void *)data) != 0) {
        perror("Falha ao criar thread de recebimento");
        free(data);
        cleanup_winsock(sock);
    }

    for (;;) {
        printf("[CLIENTE]: ");
        if (fgets(msg, TAMMAX, stdin) == NULL) {
            break;
        }

        if (strcmp(msg, "exit\n") == 0) {
            fprintf(stdout, "[INFO] Encerrando conexao.\n");
            break;
        }

        if (send(sock, msg, strlen(msg) + 1, 0) == ERRO) {
             print_winsock_error("Send Error");
             break;
        }
    }

    pthread_cancel(recv_thread);
    pthread_join(recv_thread, NULL);
    cleanup_winsock(sock);
    
    return 0;
}