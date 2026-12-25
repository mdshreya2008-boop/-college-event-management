#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 16000

void sendResponse(SOCKET client, const char *type, const char *body)
{
    char header[512];

    sprintf(header,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n\r\n",
        type, (int)strlen(body));

    send(client, header, strlen(header), 0);
    send(client, body, strlen(body), 0);
}

void serveFile(SOCKET client, char *filename, char *type)
{
    FILE *file = fopen(filename, "rb");

    if (file == NULL)
    {
        sendResponse(client, "text/plain", "File not found");
        return;
    }

    char buffer[BUFFER_SIZE];
    int bytes = fread(buffer, 1, BUFFER_SIZE - 1, file);
    buffer[bytes] = '\0';

    fclose(file);

    sendResponse(client, type, buffer);
}

int main()
{
    WSADATA wsa;
    SOCKET server, client;
    struct sockaddr_in address;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    server = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server, (struct sockaddr *)&address, sizeof(address));
    listen(server, 5);

    printf("College Event Management Server Started!\n");
    printf("Open http://localhost:8080\n");

    while (1)
    {
        client = accept(server, NULL, NULL);

        if (client == INVALID_SOCKET)
            continue;

        char request[BUFFER_SIZE] = {0};

        recv(client, request, BUFFER_SIZE - 1, 0);

        if (strncmp(request, "GET / ", 6) == 0)
        {
            serveFile(client, "index.html", "text/html");
        }
        else if (strncmp(request, "GET /style.css", 14) == 0)
        {
            serveFile(client, "style.css", "text/css");
        }
        else if (strncmp(request, "GET /script.js", 14) == 0)
        {
            serveFile(client, "script.js", "application/javascript");
        }
        else if (strncmp(request, "POST /register", 14) == 0)
        {
            char *body = strstr(request, "\r\n\r\n");

            if (body != NULL)
            {
                body += 4;

                FILE *file = fopen("registrations.txt", "a");

                if (file != NULL)
                {
                    fprintf(file, "%s\n", body);
                    fclose(file);

                    sendResponse(client, "application/json",
                        "{\"message\":\"Registration saved successfully!\"}");
                }
                else
                {
                    sendResponse(client, "application/json",
                        "{\"message\":\"Unable to save registration\"}");
                }
            }
        }
        else
        {
            sendResponse(client, "text/plain", "Page not found");
        }

        closesocket(client);
    }

    WSACleanup();
    return 0;
}
