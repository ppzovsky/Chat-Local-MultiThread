# 💬 Aplicação de Chat Cliente-Servidor (C / Winsock / Pthreads)

Esta é uma aplicação básica de chat desenvolvida em C, utilizando a API de rede Winsock para Windows e a biblioteca Pthreads para concorrência. A arquitetura multi-thread permite que tanto o cliente quanto o servidor enviem e recebam mensagens simultaneamente.

## 🌟 Recursos

  * **Comunicação Bidirecional Simultânea:** Tanto o cliente quanto o servidor podem digitar e receber mensagens ao mesmo tempo, graças ao uso de threads.
  * **API Winsock:** Compatibilidade nativa com o ambiente de rede Windows.
  * **Concorrência:** Uma **thread principal** lida com o **envio** de mensagens (lendo do teclado), e uma **thread secundária** lida com o **recebimento** de mensagens (bloqueando no socket).

## 📋 Pré-requisitos

Para compilar e executar esta aplicação, você precisará:

1.  Um ambiente de desenvolvimento C no Windows, como o **MinGW (Minimalist GNU for Windows)**.
2.  O compilador **GCC**.
3.  As bibliotecas de desenvolvimento do Winsock (incluídas no sistema operacional) e o suporte a Pthreads (disponível no MinGW).

## 🛠️ Compilação

### 1\. Servidor

Compile o arquivo do servidor (`server_win_thread.c`):

```bash
gcc server_win_thread.c -o chat_server.exe -lws2_32 -pthread
```

### 2\. Cliente

Compile o arquivo do cliente (`client_win_thread.c`):

```bash
gcc client_win_thread.c -o chat_client.exe -lws2_32 -pthread
```

## 🚀 Execução

A aplicação deve ser executada em dois terminais separados.

### 1\. Iniciar o Servidor

O servidor deve ser iniciado primeiro, pois ele aguarda conexões.

```bash
./chat_server.exe
```

O servidor exibirá uma mensagem indicando que está aguardando na porta `20032`.

### 2\. Iniciar o Cliente

O cliente deve ser iniciado em um segundo terminal, passando o endereço IP do servidor como argumento.

    ```bash
    ./chat_client.exe 127.0.0.1
    ```

### 3\. Usando o Chat

Após a conexão ser estabelecida (o servidor indicará o IP do cliente), você pode digitar mensagens em qualquer um dos terminais e a outra ponta receberá a mensagem instantaneamente, graças às threads de recebimento.

## 🛑 Finalizando a Conexão

Para encerrar a sessão de chat, digite `exit` no prompt de mensagem de qualquer um dos lados (Cliente ou Servidor).

```
Sua Mensagem: exit
```

Isso fechará o socket e encerrará a aplicação naquele lado. O lado remetente receberá uma mensagem de que a conexão foi encerrada.