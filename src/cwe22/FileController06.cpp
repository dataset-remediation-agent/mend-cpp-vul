#include <iostream>
#include <string>
#include <cstdio>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#include <filesystem>
#include <algorithm>
#define BUFFER_SIZE 1024
#define PORT 9090

const char* delete_file_6(const char* filename) {
  static char response[BUFFER_SIZE];
  std::filesystem::path base = std::filesystem::canonical("./allowed_directory");
  std::filesystem::path target = std::filesystem::weakly_canonical(base / filename);

  auto [base_end, target_rest] = std::mismatch(base.begin(), base.end(),
                                               target.begin(), target.end());
  if (base_end != base.end() || target_rest == target.end()) {
    // Path is not strictly inside the allowed directory; refuse deletion.
    return NULL;
  }

  std::remove(target.c_str());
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

