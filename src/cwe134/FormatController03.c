#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 9093

const char* format_3(const char* user_input) {
  static char response[BUFFER_SIZE];
  if (strstr(user_input, "%d") != NULL) {
    snprintf(response, sizeof(response), "Format specifier %d not allowed");
    return response;
  }
  snprintf(response, sizeof(response), "%s", user_input);
  return response;
}

int main() {
  int server_fd, new_socket;
  struct sockaddr_in address;
  socklen_t addrlen = sizeof(address);
  char buffer[BUFFER_SIZE];

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);
  bind(server_fd, (struct sockaddr*)&address, sizeof(address));
  listen(server_fd, 3);

  new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
  read(new_socket, buffer, sizeof(buffer) - 1);
  buffer[strcspn(buffer, "\r\n")] = 0;
  format_3(buffer);
  close(new_socket);
  close(server_fd);
  return 0;
}
