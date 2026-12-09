#include <iostream>
#include <string>
#include <cstdio>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 9090

const char* delete_file_5(const char* filename) {
  if (filename == NULL || strlen(filename) == 0) {
    return "Invalid filename (empty)";
  }

  // Only allow deletion of files within the fixed allowed_directory by using
  // just the basename part of the provided path.
  std::string name(filename);
  size_t pos = name.find_last_of("/\\");
  if (pos != std::string::npos) {
    name = name.substr(pos + 1);
  }

  if (name.empty() || name == "." || name == "..") {
    return "Invalid filename (empty)";
  }

  std::string full_path = std::string("./allowed_directory/") + name;
  std::remove(full_path.c_str());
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
  delete_file_5(input.c_str());
  close(new_socket);
  close(server_fd);
  return 0;
}

