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
            cout << endl << "Server disconnected." << endl;
            close(sock);
            break;
        }

        cout << endl << "Server: " << buffer << endl;
    }
}

int main() {
    int sock;
    sockaddr_in serveraddr{};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        cerr << "Error creating the socket" << endl;
        return 1;
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr);

    if (connect(sock, (sockaddr*)&serveraddr, sizeof(serveraddr)) < 0) {
        cerr << "Could not connect..." << endl;
        return 1;
    }

    cout << "Connected to server successfully!" << endl;

    thread receivethread(receivemessages, sock);
    string msg; 

    while (true) {
        getline(cin, msg);
        send(sock, msg.c_str(), msg.size(), 0);
    }

    receivethread.join();
    close(sock);

    return 0;
}