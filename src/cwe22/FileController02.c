#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <limits.h>

#define BUFFER_SIZE 1024
#define PORT 9090

const char* delete_file_2(const char* filename) {
  static char response[BUFFER_SIZE];
  char base_resolved[PATH_MAX];
  char resolved[PATH_MAX];

  if (filename == NULL || strlen(filename) == 0) {
    return "Invalid filename (empty)";
  }

  if (realpath("./", base_resolved) == NULL) {
    return "Base directory not accessible";
  }

  if (realpath(filename, resolved) == NULL) {
    return "File not found";
  }

  size_t n = strlen(base_resolved);
  if (strncmp(resolved, base_resolved, n) != 0 || resolved[n] != '/') {
    return "Unauthorized path";
  }

  if (remove(resolved) != 0) {
    return "Deletion failed";
  }

  return NULL;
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
  delete_file_2(buffer);
  close(new_socket);
  close(server_fd);
  return 0;
}
