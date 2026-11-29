#include <iostream>
#include <string>
#include <libpq-fe.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

const int BUFFER_SIZE = 1024;
#define PORT 9092

const char* exec_query_5(const std::string& query) {
  PGconn* conn = PQconnectdb("dbname=test host=localhost user=root password=1234");
  if (PQstatus(conn) == CONNECTION_OK) {
    PGresult* res = PQexec(conn, query.c_str());
    PQclear(res);
  }
  PQfinish(conn);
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
  exec_query_5(input);
  close(new_socket);
  close(server_fd);
  return 0;
}
