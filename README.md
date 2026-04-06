# Task 7 - Network Chat Application  
AA2401221  

KH5003 - Operating Systems, Security and Networking  

This task implements a network-based chat application using C++ and socket programming. The program enables real-time communication between a client and server through text messages over a TCP connection. It demonstrates networking concepts, inter-process communication, and concurrent message handling using multithreading.

## Requirements  
- Implement a client-server architecture using C/C++  
- Enable real-time communication between users over a network  
- Use socket programming with TCP protocol  
- Allow sending and receiving messages simultaneously  
- Use multithreading to handle concurrent input/output operations  
- Establish connection using IP address and port number  
- Handle client disconnection and connection errors gracefully  

## Protocol Choice  
The application uses **TCP (Transmission Control Protocol)** for communication. TCP is chosen because it provides reliable, ordered, and error-checked delivery of data, which is essential for text-based communication.