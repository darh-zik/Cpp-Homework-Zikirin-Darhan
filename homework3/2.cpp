#include <exception>
#include <compare>
#include <vector>
#include <string>
#include <iostream>
#include <concepts>
#include <utility>

//swap_first меняет местами первые элементы в паре если это возможно
//Printable проверяет возможность вывода элемента пары в std::ostream.
//Comparable проверяет возможность сравнения объектов через == и то результат, приводится к bool.
//любые вектора компилироваться не будут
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

template <typename T>
concept Printable = requires(std::ostream& out, const T& value) {
    out << value;
};
template <typename T>
concept Comparable = requires(const T& a, const T& b) {
    { a == b } -> std::convertible_to<bool>;
};

template <typename T1, typename T2>
requires Printable <T1> && Comparable <T1>
      && Printable <T2> && Comparable <T2>
struct Pair {
  T1 first;
  T2 second;
  bool operator==(const Pair& other) const {
    return (first == other.first && second == other.second);
  }
  Pair(const T1& first_input, const T2& second_input) : first(first_input), second(second_input) {}
  friend std::ostream& operator<<(std::ostream& stream, const Pair& elem) {
    stream << '(' << elem.first << ", " << elem.second << ')';
    return stream;
  }
  template <typename T>
  requires Printable<T> && Comparable<T> && std::swappable<T1>
  void swap_first(Pair<T1, T>& other) {
    std::swap(first, other.first);
}
};
int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;
  while (true) {
    std::string t;
    std::getline(std::cin, t);
    try {
    if (t == "quit") {
      break;
    }
    else if (GetnWord(t, 1) == "put") {
      if (GetnWord(t, 2) == "room") {
        rooms.push_back({GetnWord(t, 3), GetNumber(t, 4)});
      }
      else if (GetnWord(t, 2) == "course") {
        courses.push_back({GetNumber(t, 3), GetnWord(t, 4)});
      }
      else {
        throw Error();
      }
    }
    else if (GetnWord(t, 1) == "print") {
      if (GetnWord(t, 2) == "room") {
        int n = rooms.size();
        for (int i = 0; i < n; ++i) {
          std::cout << rooms[i] << ' ';
        }
      }
      else if (GetnWord(t, 2) == "course") {
        int n = courses.size();
        for (int i = 0; i < n; ++i) {
          std::cout << courses[i] << ' ';
        }
      }
      else {
        throw Error();
      }
      std::cout << '\n';
    }
    else if (GetnWord(t, 1) == "eq") {
      int i = GetNumber(t, 3);
      int j = GetNumber(t, 4);
      int n = rooms.size();
      int m = courses.size();
      bool equal = false;
      if (GetnWord(t, 2) == "room") {
        if (i >= n || j >= n || i < 0 || j < 0) {
          throw Error();
        }
        equal = (rooms[i] == rooms[j]);
      }
      else if (GetnWord(t, 2) == "course") {
        if (i >= m || j >= m || i < 0 || j < 0) {
          throw Error();
        }
        equal = (courses[i] == courses[j]);
      }
      else {
        throw Error();
      }
      if (equal) {
        std::cout << "equal\n";
      }
      else {
        std::cout << "not equal\n";
      }
    }
    else if (GetnWord(t, 1) == "find") {
      if (GetnWord(t, 2) == "room") {
        std::string elem = GetnWord(t, 3);
        int n = rooms.size();
        int j = -1;
        for (int i = 0; i < n; ++i) {
          if (elem == rooms[i].first) {
            j = i;
            break;
          }
        }
        if (j == -1) {
          throw Error();
        }
        std::cout << rooms[j] << '\n';
      }
      else if (GetnWord(t, 2) == "course") {
        int elem = GetNumber(t, 3);
        int n = courses.size();
        int j = -1;
        for (int i = 0; i < n; ++i) {
          if (elem == courses[i].first) {
            j = i;
            break;
          }
        }
        if (j == -1) {
          throw Error();
        }
        std::cout << courses[j] << '\n';
      }
      else {
        throw Error();
      }
    }
    else if (GetnWord(t, 1) == "swap") {
      int i = GetNumber(t, 3);
      int j = GetNumber(t, 4);
      int n = rooms.size();
      int m = courses.size();
      bool equal = false;
      if (GetnWord(t, 2) == "room") {
        if (i >= n || j >= n || i < 0 || j < 0) {
          throw Error();
        }
        rooms[i].swap_first(rooms[j]);
      }
      else if (GetnWord(t, 2) == "course") {
        if (i >= m || j >= m || i < 0 || j < 0) {
          throw Error();
        }
        courses[i].swap_first(courses[j]);
      }
      else {
        throw Error();
      }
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