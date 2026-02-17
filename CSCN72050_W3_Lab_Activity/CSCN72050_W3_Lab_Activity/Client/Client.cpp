#include <windows.networking.sockets.h>
#pragma comment(lib, "Ws2_32.lib")

#include <iostream>
using namespace std;

// Struct to send to server
struct CarData {
    int Vin;
    char Make[50];
    char Model[50];
    float MSRP;
};

int main()
{
    // Start Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "WSAStartup failed\n";
        return 0;
    }

    // Create TCP socket
    SOCKET ClientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (ClientSocket == INVALID_SOCKET) {
        cout << "Socket creation failed\n";
        WSACleanup();
        return 0;
    }

    // Server address
    sockaddr_in SvrAddr;
    SvrAddr.sin_family = AF_INET;
    SvrAddr.sin_port = htons(27000);
    SvrAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(ClientSocket, (struct sockaddr*)&SvrAddr, sizeof(SvrAddr)) == SOCKET_ERROR) {
        cout << "Connection failed\n";
        closesocket(ClientSocket);
        WSACleanup();
        return 0;
    }

    cout << "Connected to server.\n";

    // MAIN LOOP
    while (true)
    {
        CarData car;

        cout << "\nEnter VIN (0 to quit): ";
        cin >> car.Vin;

        if (car.Vin == 0) {
            // Send termination object
            send(ClientSocket, (char*)&car, sizeof(CarData), 0);
            cout << "Sent termination signal. Closing client.\n";
            break;
        }

        cout << "Enter Make: ";
        cin >> car.Make;

        cout << "Enter Model: ";
        cin >> car.Model;

        cout << "Enter MSRP: ";
        cin >> car.MSRP;

        // Send struct to server
        int bytesSent = send(ClientSocket, (char*)&car, sizeof(CarData), 0);

        if (bytesSent == SOCKET_ERROR) {
            cout << "Send failed\n";
            break;
        }

        cout << "Car object sent to server.\n";
    }

    // Cleanup
    closesocket(ClientSocket);
    WSACleanup();

    return 1;
}