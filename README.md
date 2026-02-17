
## My First Docker Container (Client–Server Application)

This project implements a simple TCP client–server architecture where:

- The **server** runs inside a Docker container (Ubuntu image)
- The **client** runs on Windows using Winsock
- Both communicate over **TCP port 27000**
- The server receives `CarData` objects and prints them until a VIN of `0` is received


