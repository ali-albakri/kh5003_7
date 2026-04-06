#include <iostream>
#include <thread>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

#define PORT 54000 //port number the server will use

//function to receive messages from client
void receivemessages(int sock) {
    char buffer[1024]; //buffer to store incoming message

    while (true) { //keep receiving messages continuously
        memset(buffer, 0, sizeof(buffer)); //clear buffer before using it
        int bytesreceived = recv(sock, buffer, sizeof(buffer), 0); //receive message from client

        if (bytesreceived <= 0) { //if client disconnects or error happens
            cout << endl << "Client disconnected." << endl;
            close(sock);
            break;
        }

        cout << endl << "Client: " << buffer << endl;
    }
}

int main() {
    int serversocket, sock; //serversocket = main socket, sock = client socket
    sockaddr_in serveraddr{}, clientaddr{}; //address structures
    socklen_t clientsize = sizeof(clientaddr); //size of client address

    serversocket = socket(AF_INET, SOCK_STREAM, 0); //create socket (IPv4, TCP)

    if (serversocket == -1) {
        cerr << "Error creating the socket!" << endl;
        return 1;
    }

    //set server address details
    serveraddr.sin_family = AF_INET; //IPv4
    serveraddr.sin_port = htons(PORT); //convert port to network format
    serveraddr.sin_addr.s_addr = INADDR_ANY; //accept any IP

    //bind socket to IP and port
    if (bind(serversocket, (sockaddr*)&serveraddr, sizeof(serveraddr)) < 0) {
        cerr << "Binding failed..." << endl;
        return 1;
    }

    //start listening for incoming connections
    if (listen(serversocket, 1) < 0) {
        cerr << "Listening failed..." << endl;
        return 1;
    }

    cout << "Server is listening on port " << PORT << "..." << endl;

    //accept a client connection
    sock = accept(serversocket, (sockaddr*)&clientaddr, &clientsize);

    if (sock < 0) {
        cerr << "Accept failed..." << endl;
        return 1;
    }

    cout << "Client connected successfully!" << endl;

    thread receivethread(receivemessages, sock); //start a thread to receive messages
    string msg;

    while (true) {
        getline(cin, msg); //read message from keyboard
        send(sock, msg.c_str(), msg.size(), 0); //send message to client
    }

    receivethread.join(); //wait for thread to finish
    close(serversocket); //close server socket

    return 0;
}