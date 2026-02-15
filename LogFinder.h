#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string_view>
#include <iostream>

class LogFinder {
public:
  LogFinder(char *&path,char *&keyword); 
  ~LogFinder();
  void Run();
private:
  char *keyword;
  char *log_file_path;
  int opened_file;
  char *mem_map;
  struct stat sb;
  std::string_view file_view;

  bool GetFileSize();
  bool OpenFile();
  bool MapMemory();
  void StringifyLogs();
};


