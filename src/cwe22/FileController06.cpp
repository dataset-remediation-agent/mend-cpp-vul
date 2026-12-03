#include <iostream>
#include <string>
#include <cstdio>
#include <stdlib.h>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 9090

const char* delete_file_6(const char* filename) {
  static char response[BUFFER_SIZE];
  char full_path[BUFFER_SIZE];
  snprintf(full_path, sizeof(full_path), "%s/%s", "./allowed_directory/", filename);

  char resolved_base[BUFFER_SIZE];
  char resolved_full[BUFFER_SIZE];

  if (realpath("./allowed_directory/", resolved_base) == NULL) {
    return NULL;
  }

  if (realpath(full_path, resolved_full) == NULL) {
    return NULL;
  }

  size_t base_len = strlen(resolved_base);
  if (strncmp(resolved_full, resolved_base, base_len) == 0 &&
      resolved_full[base_len] == '/') {
    std::remove(resolved_full);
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
  std::string input(buffer);
  size_t pos = input.find_first_of("\r\n");
  if (pos != std::string::npos) {
    input.erase(pos);
  }
  delete_file_6(input.c_str());
  close(new_socket);
  close(server_fd);
  return 0;
}

