#include <exception>
#include <compare>
#include <vector>
#include <string>
#include <iostream>
#include <concepts>
#include <unordered_map>
#include <utility>

// Copy-and-swap реализован в operator=(const Draft& other) создаётся копия в buffer, затем происходит обмен через Swap
// Move-and-swap реализован в operator=(Draft&& other) создаётся buffer с помощью конструктора перемещения, затем происходит Swap
// move a a ничего не происходит (данные в а сохраняются)

class Error : public std::exception {
 public:
  std::string message_;
  Error(const std::string& message) : message_(message) {}
  Error() : message_("Error\n") {}
  const char* what() const noexcept override {
    return message_.c_str();
  }
};

std::string GetnWord(std::string request, int n);
int GetNumber(std::string request, int n);
bool IsNumber(std::string word);

class Draft {
 public:
  char* data;
  size_t size;
  size_t capacity;
  Draft() : data(nullptr), size(0), capacity(0) {}
  ~Draft() { 
    delete[] data;
  }
  Draft(const Draft& other) {
    size = other.size;
    capacity = other.capacity;
    if (other.data == nullptr) {
      data = nullptr;
    }
    else {
      data = new char[capacity];
      for (size_t i = 0; i < size; ++i) {
        data[i] = other.data[i];
      }
    }
  }
  Draft(Draft&& other) {
    size = other.size;
    capacity = other.capacity;
    data = other.data;
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
  }
  void Swap(Draft& other) {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
  }
  Draft& operator=(const Draft& other) {
    Draft buffer(other);
    Swap(buffer);
    return *this;
  }
  Draft& operator=(Draft&& other) {
    Draft buffer(std::move(other));
    Swap(buffer);
    return *this;
  }
  void append(const std::string& text) {
    size_t new_size = size + text.size();
    if (new_size > capacity) {
      size_t new_capacity = capacity;
      while (new_capacity < new_size) {
        if (new_capacity == 0) {
          new_capacity = 1;
        }
        new_capacity *= 2;
      }
      char* new_data = new char[new_capacity];
      for (size_t i = 0; i < size; ++i) {
        new_data[i] = data[i];
      }
      delete[] data;
      data = new_data;
      capacity = new_capacity;
    }
    for (size_t i = size; i < new_size; ++i) {
      data[i] = text[i - size];
    }
    size = new_size;
  }
  void clear() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
  }
  friend std::ostream& operator<<(std::ostream& stream, const Draft& elem) {
    if (elem.size == 0) {
      stream << "(empty)";
    }
    for (size_t i = 0; i < elem.size; ++i) {
      stream << elem.data[i];
    }
    return stream;
  }
};

int main() {
  std::unordered_map<std::string, Draft> drafts;
  while (true) {
    std::string t;
    std::getline(std::cin, t);
    try {
    if (t == "quit") {
      break;
    } 
    else if (GetnWord(t, 1) == "new") {
      drafts[GetnWord(t,2)] = Draft();
    }
    else if (GetnWord(t, 1) == "show") {
      std::string name = GetnWord(t, 2);
      auto it = drafts.find(name);
      if (it == drafts.end()) {
        throw Error();
      }
      std::cout << drafts[name] << '\n';
    }
    else if (GetnWord(t, 1) == "append") {
      std::string name = GetnWord(t, 2);
      auto it = drafts.find(name);
      if (it == drafts.end()) {
        throw Error();
      }
      drafts[name].append(GetnWord(t, 3));
    }
    else if (GetnWord(t, 1) == "copy") {
      std::string name1 = GetnWord(t, 2);
      auto it1 = drafts.find(name1);
      if (it1 == drafts.end()) {
        throw Error();
      }
      std::string name2 = GetnWord(t, 3);
      auto it2 = drafts.find(name2);
      if (it2 == drafts.end()) {
        throw Error();
      }
      drafts[name1] = drafts[name2];
    }
    else if (GetnWord(t, 1) == "move") {
      std::string name1 = GetnWord(t, 2);
      auto it1 = drafts.find(name1);
      if (it1 == drafts.end()) {
        throw Error();
      }
      std::string name2 = GetnWord(t, 3);
      auto it2 = drafts.find(name2);
      if (it2 == drafts.end()) {
        throw Error();
      }
      drafts[name1] = std::move(drafts[name2]);
    }
    else {
      throw Error();
    }
    }
    catch (const Error& error) {
      std::cout << error.what();
    }
  }
  return 0;
}


std::string GetnWord(std::string request, int n) {
  int start = 0;
  int j = 1;
  auto end = request.find(' ', 0);
  size_t len = request.size();
  while (start < len && j < n) {
    if (end == std::string::npos) {
      return "";
    }
    start = end + 1;
    while (start < len && request[start] == ' ') {
      ++start;
    }
    end = request.find(' ', start);
    ++j;
  }
  return request.substr(start, end - start);
}

//проверка на число
bool IsNumber(std::string word) {
  int i = 0;
  size_t n = word.size();
  bool ans = (n > 0);
  if (ans && word[0] == '-') {
    ++i;
    if (i == n) {
      ans = false;
    }
  }
  for (i; i < n; ++i) {
    //такое тупо быстрее писалось чем гуглить их коды в ASCII и все такое
    if (word[i] != '1' && word[i] != '2' && word[i] != '3' && word[i] != '4' && word[i] != '5' && word[i] != '6' && word[i] != '7' && word[i] != '8' && word[i] != '9' && word[i] != '0') {
      ans = false;
      break;
    }
  }
  return ans;
}
int GetNumber(std::string request, int n) {
  int start = 0;
  int j = 1;
  auto end = request.find(' ', 0);
  size_t len = request.size();
  if (n < 1) {
    throw Error();
  }
  while (start < len && j < n) {
    if (end == std::string::npos) {
      throw Error();
    }
    start = end + 1;
    while (start < len && request[start] == ' ') {
      ++start;
    }
    end = request.find(' ', start);
    ++j;
  }
  if (end == std::string::npos) {
    end = len;
  }
  if (IsNumber(request.substr(start, end - start))) {
    int ans = 0;
    bool sign = false;
    if (request[start] == '-') {
      sign = true;
      ++start;
    }
    for (int i = start; i < end; ++i) {
      int t = (request[i] - '0');
      // std::cout << i << ' ' << t << '\n';
      ans *= 10;
      ans += t;
    }
    if (sign) {
      ans *= -1;
    }
    return ans;
  }
  throw Error();
}