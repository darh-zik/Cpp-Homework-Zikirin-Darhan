#include <compare>
#include <concepts>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

//метод ActiveCount() показываем кол-во занятых устройтв
//в выводе видно что все уничтожается привем в обратном порядке от создания

class PrinterGuard {
 private:
  std::string name_;
  bool acquired_;
  static int activecount_;
 public:
  //запретим копирование через конструктор и через = чтобы не получилось что одним ресурсов владеют сразу двое
  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;
  PrinterGuard(const std::string& name) : name_(name), acquired_(true) {
    ++activecount_;
    std::cout << "acquired " << name << '\n';
  }
  ~PrinterGuard() {
    if (acquired_) {
      acquired_ = false;
      --activecount_;
      std::cout << "released " << name_ << '\n';
    }
  }
  void use() {
    if (acquired_) {
      std::cout << "using " << name_ << '\n';
    }
  }
  static bool IsFree() {
    return activecount_ == 0;
  }
  static int ActiveCount() {
    return activecount_;
  }
};
int PrinterGuard::activecount_ = 0;
int main() {
  //обычное завершение
  {
    PrinterGuard printer("lab-printer");
    PrinterGuard lamp("lab-lamp");
    std::cout << "now acquired " << PrinterGuard::ActiveCount() << " devices" << '\n';
    printer.use();
  }
  if (PrinterGuard::IsFree()) {
    std::cout << "free\n";
  }
  // Завершение через исключение
  try {
    {
      PrinterGuard printer("lab-printer");
      throw std::runtime_error("simulated failure");
    }
  }
  catch (const std::exception& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  if (PrinterGuard::IsFree()) {
    std::cout << "free\n";
  }
  std::cout << "now acquired " << PrinterGuard::ActiveCount() << " devices" << '\n';
  return 0;
}