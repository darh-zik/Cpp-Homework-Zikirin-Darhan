#include <exception>
#include <vector>
#include <string>
#include <iostream>
// я добавил best и average первое выводит айди:оценка от лабороторной с самой высокой оценкой? если таких несколько то у последней, 
// второе просто среднюю оценку за все лабы, если повторяется id то берется последняя оценка за эту лабораторную

std::string GetnWord(std::string request, int n);
int GetNumber(std::string request, int n);
bool IsNumber(std::string word);
struct lab {
  int id;
  int score;
};
double Average(const std::vector<lab>& labs);
int TheBest(const std::vector<lab>& labs);

class LabError : public std::exception {
 public:
  std::string message_;
  LabError(const std::string& message) : message_(message) {}
  const char* what() const noexcept override {
    return message_.c_str();
  }
};

class ParseError : public LabError {
 public:
  ParseError() : LabError("unknown command") {}
  ParseError(const std::string& message) : LabError(message) {}
};
class ArgumentsError : public ParseError {
 public:
  ArgumentsError() : ParseError("too many arguments in add") {}
};
class GettingNumberError : public ParseError {
 public:
  GettingNumberError() : ParseError("invalid number format") {}
};
class RangeError : public LabError {
 public:
  RangeError() : LabError("score out of range") {}
};
class StateError : public LabError {
 public:
  StateError(const std::string& message) : LabError(message) {}
};


int main() {
  std::vector <lab> labs (0);
  while (true) {
    std::string t;
    std::getline(std::cin, t);
    try {
    if (t == "stop") {
      break;
    }
    else if (GetnWord(t, 1) == "add") {
      int id = GetNumber(t, 2);
      int score = GetNumber(t, 3);
      // std::cout << id << " " << score << "\n";
      if (GetnWord(t, 4) != "") {
        throw ArgumentsError();
      }
      else if (score < 0 || score > 10) {
        throw RangeError();
      }
      else {
        labs.push_back({id, score});
      }
    }
    else if (t == "list") {
      int n = labs.size();
      if (n == 0) {
        std::cout << "(empty)\n";
      }
      else {
        for (int i = 0; i < n; ++i) {
          std::cout << labs[i].id << ":" << labs[i].score << ' ';
        }
        std::cout << '\n';
      }
    }
    else if (t == "undo") {
      int n = labs.size();
      if (n == 0) {
        throw StateError("nothing to undo");
      }
      else {
        labs.pop_back();
      }
    }
    else if (t == "average") {
      std::cout << Average(labs) << '\n';
    }
    else if (t == "best") {
      int best = TheBest(labs);
      std::cout << labs[best].id << ':' << labs[best].score <<'\n';
    }
    else {
      throw ParseError();
    }
    }
    catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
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
    throw GettingNumberError();
  }
  while (start < len && j < n) {
    if (end == std::string::npos) {
      throw GettingNumberError();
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
  throw GettingNumberError();
}
int MarkPreviousWithTheSameID(const std::vector<lab>& labs, int i) {
  int n = labs.size();
  int id = labs[i].id;
  --i;
  for (i; i >= 0; --i) {
    if (labs[i].id == id) {
      return labs[i].score;
    }
  }
  return 0;
}
bool IsExistWithTheSameID(const std::vector<lab>& labs, int i) {
  int n = labs.size();
  int id = labs[i].id;
  --i;
  for (i; i >= 0; --i) {
    if (labs[i].id == id) {
      return true;
    }
  }
  return false;
}

double Average(const std::vector<lab>& labs) {
  int n = labs.size();
  if (n == 0) {
    throw StateError("nothing to averaging");
  }
  else {
    int sum = 0;
    int idn = 0;
    for (int i = 0; i < n; ++i) {
      if (!IsExistWithTheSameID(labs, i)) {
        ++idn;
      }
      sum += labs[i].score - MarkPreviousWithTheSameID(labs, i);
    }
    double avg = static_cast<double>(sum) / idn;
    return avg;
  }
}

int TheBest(const std::vector<lab>& labs) {
  int n = labs.size();
  if (n == 0) {
    throw StateError("nothing to choosing best");
  }
  else {
    int best = 0;
    for (int i = 0; i < n; ++i) {
      if (labs[best].score <= labs[i].score) {
        best = i;
      }
    }
    return best;
  }
}