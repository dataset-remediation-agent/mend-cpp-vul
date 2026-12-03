#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 9090

const char* delete_file_3(const char* filename) {
  static char response[BUFFER_SIZE];
  char full_path[BUFFER_SIZE];
  char resolved_base[PATH_MAX];
  char resolved_path[PATH_MAX];

  if (realpath("./allowed_directory/", resolved_base) == NULL) {
    return NULL;
  }

  snprintf(full_path, sizeof(full_path), "%s/%s", "./allowed_directory/", filename);

  if (realpath(full_path, resolved_path) == NULL) {
    return NULL;
  }

  size_t base_len = strlen(resolved_base);
  if (strncmp(resolved_path, resolved_base, base_len) != 0 || resolved_path[base_len] != '/') {
    return NULL;
  }

  remove(resolved_path);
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
  delete_file_3(buffer);
  close(new_socket);
  close(server_fd);
  return 0;
}
