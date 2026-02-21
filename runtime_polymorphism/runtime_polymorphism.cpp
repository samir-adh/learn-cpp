#include <cstddef>
#include <cstdio>
#include <iostream>

struct Logger {
  virtual ~Logger() = default;
  virtual void log_transfer(long from, long to, double amount) = 0;
};

struct FileLogger : Logger {
  void log_transfer(long from, long to, double amount) override {
    std::cout << "[file] " << from << ", " << to << ", " << amount << std::endl;
  }
};

struct ConsoleLogger : Logger {
  void log_transfer(long from, long to, double amount) override {
    std::cout << "[console] " << from << ", " << to << ", " << amount
              << std::endl;
  }
};

struct AccountDatabase {
  virtual ~AccountDatabase() = default;
  virtual double get_account(long account_id) = 0;
  virtual void set_account(long account_id, double value) = 0;
};

struct Account {
  bool is_active = false;
  long id = 0;
  double value = 0;
};

struct InMemoryDatabase : AccountDatabase {
private:
  size_t accounts_counter = 0;
  size_t database_size = 256;
  Account *database;

public:
  InMemoryDatabase() { database = new Account[database_size]; };
  ~InMemoryDatabase() { delete[] database; }
  double get_account(long account_id) override {
    for (auto i = 0; i < accounts_counter; i++) {
      auto account = database[i];
      if (account_id == account.id && account.is_active) {
        return account.value;
      }
    }
    // If we can't, we create an account and set its value accordingly
    auto new_account = Account{
        true,
        account_id,
        100,
    };
    database[accounts_counter++] = new_account;
    return new_account.value;
  }

  void set_account(long account_id, double value) override {
    // Find the corresponding account
    for (auto i = 0; i < accounts_counter; i++) {
      auto& account = database[i];
      if (account_id == account.id && account.is_active) {
        account.value = value;
        return;
      }
    }
    std::cout << "invalid account id: " << account_id << std::endl;
  }
};

struct Bank {
private:
  Logger *logger;
  AccountDatabase &database;

public:
  Bank(Logger *logger, AccountDatabase &database)
      : logger{logger}, database{database} {}
  void set_logger(Logger *logger) { this->logger = logger; }

  void make_transfer(long from, long to, double amount) {
    auto from_account_value = database.get_account(from);
    database.set_account(from, from_account_value - amount);

    auto to_account_value = database.get_account(to);
    database.set_account(to, to_account_value + amount);

    logger->log_transfer(from, to, amount);
  }

  double get_account(long account_id) {
    return database.get_account(account_id);
  }
};

int main() {

  FileLogger file_logger;
  InMemoryDatabase database;
  Bank bank{&file_logger, database};
  bank.make_transfer(19, 22, 36.80);
  std::cout << "account 19 value : " << bank.get_account(19) << std::endl;
  bank.make_transfer(4, 212, 54.80);
  std::cout << "account 212 value : " << bank.get_account(212) << std::endl;
  ConsoleLogger cli_logger;
  bank.set_logger(&cli_logger);
  bank.make_transfer(67, 12, 14.20);
  std::cout << "account 67 value : " << bank.get_account(67) << std::endl;
}