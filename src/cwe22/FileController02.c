#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 9090

const char* delete_file_2(const char* filename) {
  if(filename == NULL || strlen(filename) == 0) {
    return "Invalid filename (empty)";
  }

  char *base = realpath(".", NULL);
  if (base == NULL) {
    return "Unable to resolve base directory";
  }

  char *resolved = realpath(filename, NULL);
  if (resolved == NULL) {
    free(base);
    return "Invalid filename (unresolvable)";
  }

  size_t base_len = strlen(base);
  if (strncmp(resolved, base, base_len) != 0 || resolved[base_len] != '/') {
    free(base);
    free(resolved);
    return "Invalid filename (outside base directory)";
  }

  remove(resolved);

  free(base);
  free(resolved);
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
