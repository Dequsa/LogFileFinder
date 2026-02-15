#include "LogFinder.h"

int main(int argc, char *argv[])
{
  if (argc < 3)
  {
    std::cerr << "Not enough parameters.\nUsage ./LogFinder ..path.. ..keyword..";
    return 1;
  }
  LogFinder Finder(argv[1], argv[2]);
  Finder.Run();
  return 0;
}

// class definition
LogFinder::LogFinder(char *&path,char *&looked_word) :  log_file_path(path),
                                                     keyword(looked_word)
{
}

LogFinder::~LogFinder() 
{
  munmap(mem_map, sb.st_size);
  close(opened_file);
}

bool LogFinder::GetFileSize()
{
  if(fstat(opened_file, &sb))
  { 
    return true;
  }

  return false;
}

bool LogFinder::OpenFile()
{
  opened_file = open(log_file_path, O_RDONLY);
  if(opened_file == -1)
  {
    return true;
  }

  return false;
}

bool LogFinder::MapMemory()
{
  mem_map = static_cast<char*>(mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, opened_file, 0));

  if (mem_map == MAP_FAILED)
  {
    return true;
  }
  return false;
}

void LogFinder::StringifyLogs()
{
  file_view = std::string_view(mem_map, sb.st_size);
}

void LogFinder::Run()
{
  if(OpenFile())
  {
    std::cerr << "Error while opening the file\n";
    return;
  }

  if(GetFileSize())
  {
    std::cerr << "Error while getting file size.\n";
  }

  if(MapMemory())
  {
    std::cerr << "Error while mapping the memory of a file.\n";
  }

  StringifyLogs();

  std::cout << sb.st_size << '\n';
  std::cout << file_view.substr(0, 10);
}
