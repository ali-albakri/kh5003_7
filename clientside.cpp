#include <iostream>
#include <thread>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

#define PORT 54000 //port number the server will use

//function to receive messages from server
void receivemessages(int sock) {
    char buffer[1024]; //buffer to store incoming message

    while (true) { //keep receiving messages continuously
        memset(buffer, 0, sizeof(buffer)); //clear buffer before using it
        int bytesreceived = recv(sock, buffer, sizeof(buffer), 0); //receive message from server

        if (bytesreceived <= 0) { //if server disconnects or error happens
            cout << endl << "Server disconnected." << endl;
            close(sock);
            break;
        }

        cout << endl << "Server: " << buffer << endl;
    }
}

int main() {
    int sock; //socket for connection
    sockaddr_in serveraddr{}; //server address structure

    //create socket (IPv4, TCP)
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        cerr << "Error creating the socket" << endl;
        return 1;
    }

    //set server address details
    serveraddr.sin_family = AF_INET; //IPv4
    serveraddr.sin_port = htons(PORT); //convert port

    //convert IP address from text to binary
    inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr);

    //connect to the server
    if (connect(sock, (sockaddr*)&serveraddr, sizeof(serveraddr)) < 0) {
        cerr << "Could not connect..." << endl;
        return 1;
    }

    cout << "Connected to server successfully!" << endl;

    thread receivethread(receivemessages, sock); //start thread to receive messages
    string msg; 

    while (true) { //main thread handles sending messages
        getline(cin, msg); //read from keyboard
        send(sock, msg.c_str(), msg.size(), 0); //send to server
    }

    receivethread.join(); //wait for thread
    close(sock); //closes the socket

    return 0;
}