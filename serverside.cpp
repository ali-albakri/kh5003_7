#include <iostream>
#include <thread>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

#define PORT 54000

void receivemessages(int sock) {
    char buffer[1024];

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytesreceived = recv(sock, buffer, sizeof(buffer), 0);

        if (bytesreceived <= 0) {
            cout << endl << "Client disconnected." << endl;
            close(sock);
            break;
        }

        cout << endl << "Client: " << buffer << endl;
    }
}

int main() {
    int serversocket, sock;
    sockaddr_in serveraddr{}, clientaddr{};
    socklen_t clientsize = sizeof(clientaddr);

    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serversocket == -1) {
        cerr << "Error creating the socket!" << endl;
        return 1;
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serversocket, (sockaddr*)&serveraddr, sizeof(serveraddr)) < 0) {
        cerr << "Binding failed..." << endl;
        return 1;
    }

    if (listen(serversocket, 1) < 0) {
        cerr << "Listening failed..." << endl;
        return 1;
    }

    cout << "Server is listening on port " << PORT << "..." << endl;

    sock = accept(serversocket, (sockaddr*)&clientaddr, &clientsize);

    if (sock < 0) {
        cerr << "Accept failed..." << endl;
        return 1;
    }

    cout << "Client connected successfully!" << endl;

    thread receivethread(receivemessages, sock);
    string msg;

    while (true) {
        getline(cin, msg); 
        send(sock, msg.c_str(), msg.size(), 0);
    }

    receivethread.join();
    close(serversocket);

    return 0;
}