#include <iostream>
#include <string>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <filesystem>
#include <system_error>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 9090

const char* delete_file_5(const char* filename) {
  if(filename == NULL || strlen(filename) == 0) {
    return "Invalid filename (empty)";
  }
  namespace fs = std::filesystem;
  std::error_code error;
  const auto base = fs::canonical("./allowed_directory", error);
  if (error) {
    return "Invalid filename (deletion directory unavailable)";
  }

  const fs::path requested(filename);
  const auto name = requested.filename();
  if (name.empty() || name == "." || name == "..") {
    return "Invalid filename (expected a file or directory name)";
  }

  // Resolve parent symlinks, but remove a final symlink itself, not its target.
  const auto parent = fs::canonical(requested.has_parent_path() ? requested.parent_path() : fs::path("."), error);
  if (error) {
    return "Invalid filename (parent directory unavailable)";
  }
  const auto target = parent / name;
  const auto match = std::mismatch(base.begin(), base.end(), target.begin(), target.end());
  if (match.first != base.end() || match.second == target.end()) {
    return "Invalid filename (outside deletion directory)";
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
  delete_file_5(input.c_str());
  close(new_socket);
  close(server_fd);
  return 0;
}

