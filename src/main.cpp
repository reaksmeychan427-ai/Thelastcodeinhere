#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <cxxopts.hpp>
#include <tabulate/table.hpp>
#include "AuthManager.hpp"
#include "BudgetManager.hpp"

#ifdef _WIN32
#include <conio.h>
#endif

using namespace tabulate;

#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define CYAN    "\033[36m"
#define YELLOW  "\033[33m"
#define MAGENTA "\033[35m"
#define RED     "\033[31m"
#define BOLD    "\033[1m"

void enableANSI() {
#ifdef _WIN32
    system("chcp 65001 > nul");
    system("");
#endif
}

// =============================================
//  HIDDEN PASSWORD INPUT
// =============================================
std::string getPassword() {
    std::string password = "";
    char ch;
#ifdef _WIN32
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') {
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b";
            }
        } else {
            password += ch;
            std::cout << "*";
        }
    }
#else
    while ((ch = getchar()) != '\n') {
        if (ch == 127 || ch == '\b') {
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b";
            }
        } else {
            password += ch;
            std::cout << "*";
        }
    }
#endif
    std::cout << "\n";
    return password;
}

// =============================================
//  WELCOME BANNER
// =============================================
void printBanner() {
    std::string line(68, '#');
    std::cout << "\n" << GREEN << BOLD;
    std::cout << "  " << line << "\n";
    std::cout << "  #" << std::string(66, ' ') << "#\n";
    std::cout << "  #" << "          $$   WELCOME TO BUDGET MANAGER   $$              " << "  #\n";
    std::cout << "  #" << std::string(66, ' ') << "#\n";
    std::cout << "  #" << "                Personal Finance Tracker v2.0                 " << "#\n";
    std::cout << "  #" << std::string(66, ' ') << "#\n";
    std::cout << "  " << line << "\n";
    std::cout << RESET << "\n";
}

// =============================================
//  LOADING BAR
// =============================================
void loadingBar(const std::string& label) {
    std::cout << "\n  " << GREEN << BOLD << label << RESET << "\n";
    std::cout << "  Loading: [";
    for (int i = 0; i <= 40; i++) {
        std::cout << GREEN << BOLD << "#" << RESET;
        std::cout.flush();
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
    }
    std::cout << "] " << GREEN << BOLD << "100%" << RESET << "\n\n";
    std::cout << "  " << GREEN << BOLD << "[OK] Login Successful!" << RESET << "\n\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(600));
}

// =============================================
//  LOGIN MENU
// =============================================
void printLoginMenu() {
    std::cout << GREEN << BOLD;
    std::cout << "\n  ####################################################\n";
    std::cout << "  #                                                  #\n";
    std::cout << "  #          >>>  SELECT LOGIN OPTION  <<<           #\n";
    std::cout << "  #                                                  #\n";
    std::cout << "  ####################################################\n\n";
    std::cout << RESET;

    Table table;
    table.add_row({"No", "Options"});
    table[0].format()
        .font_style({FontStyle::bold})
        .font_color(Color::cyan);

    table.add_row({"1", " --> Login"});
    table.add_row({"2", " [+] Register New Account"});
    table.add_row({"3", " [~] Continue as Guest (read-only)"});
    table.add_row({"4", " [x] Exit"});

    table.column(0).format().width(5);
    table.column(1).format().width(42);

    table[1][1].format().font_color(Color::green);
    table[2][1].format().font_color(Color::cyan);
    table[3][1].format().font_color(Color::yellow);
    table[4][1].format().font_color(Color::red);

    std::cout << table << "\n";
    std::cout << GREEN << BOLD << "  >> Choose your option (1-4): " << RESET;
}

// =============================================
//  MAIN MENU
// =============================================
void printMainMenu(const std::string& username, bool isGuest) {
    std::cout << "\n" << MAGENTA << BOLD;
    std::cout << "  $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n";
    std::cout << "  $                                                    $\n";
    std::cout << "  $       >>>  BUDGET MANAGER DASHBOARD  <<<          $\n";
    std::cout << "  $                                                    $\n";
    std::cout << "  $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n";
    std::cout << RESET << "\n";

    std::cout << "  " << GREEN << BOLD << "[+] Current user: " << username;
    if (isGuest) std::cout << " (Guest - Read Only)";
    std::cout << RESET << "\n\n";

    Table table;
    table.add_row({"No", "Options"});
    table[0].format()
        .font_style({FontStyle::bold})
        .font_color(Color::cyan);

    table.add_row({"1", " [$] Add Transaction"});
    table.add_row({"2", " [=] View / Filter Transactions"});
    table.add_row({"3", " [#] Monthly Summary"});
    table.add_row({"4", " [%] Category Breakdown"});
    table.add_row({"5", " [~] Edit Transaction"});
    table.add_row({"6", " [X] Delete Transaction"});
    table.add_row({"7", " [!] Check Budget Warnings"});
    table.add_row({"8", " [>] Save & Logout"});

    table.column(0).format().width(5);
    table.column(1).format().width(42);

    table[1][1].format().font_color(Color::green);
    table[2][1].format().font_color(Color::cyan);
    table[3][1].format().font_color(Color::yellow);
    table[4][1].format().font_color(Color::yellow);
    table[5][1].format().font_color(Color::magenta);
    table[6][1].format().font_color(Color::red);
    table[7][1].format().font_color(Color::red);
    table[8][1].format().font_color(Color::cyan);

    std::cout << table << "\n";
    std::cout << GREEN << BOLD << "  >> Choose your option (1-8): " << RESET;
}

// =============================================
//  AUTH
// =============================================
bool handleAuth(AuthManager& auth, User*& outUser, User& guestHolder) {
    printLoginMenu();

    int choice; std::cin >> choice;
    std::string username, password;

    if (choice == 1) {
        std::cout << "\n  " << GREEN << "[>] Username: " << RESET;
        std::cin >> username;
        std::cout << "  " << GREEN << "[*] Password: " << RESET;
        std::cin.ignore();
        password = getPassword();
        if (!auth.login(username, password)) {
            std::cout << "\n  " << RED << BOLD << "[!!] Invalid username or password." << RESET << "\n";
            return false;
        }
        outUser = &auth.getUser(username);
        loadingBar("Loading Dashboard...");
        return true;

    } else if (choice == 2) {
        std::cout << "\n  " << GREEN << "[>] New Username: " << RESET;
        std::cin >> username;
        std::cout << "  " << GREEN << "[*] New Password: " << RESET;
        std::cin.ignore();
        password = getPassword();
        if (!auth.registerUser(username, password)) {
            std::cout << "\n  " << RED << BOLD << "[!!] Username already exists." << RESET << "\n";
            return false;
        }
        outUser = &auth.getUser(username);
        loadingBar("Setting up your account...");
        return true;

    } else if (choice == 3) {
        guestHolder = auth.getGuestUser();
        outUser = &guestHolder;
        loadingBar("Loading Guest Mode...");
        return true;

    } else {
        return false;
    }
}

// =============================================
//  BUDGET MENU LOOP
// =============================================
void budgetMenu(BudgetManager& manager, AuthManager& auth, User& user) {
    int choice;
    do {
        printMainMenu(user.username, user.isGuest);
        std::cin >> choice;

        switch (choice) {
            case 1: manager.addTransaction();    break;
            case 2: manager.filterMenu();        break;
            case 3: manager.monthlySummary();    break;
            case 4: manager.categoryBreakdown(); break;
            case 5: manager.editTransaction();   break;
            case 6: manager.deleteTransaction(); break;
            case 7: manager.checkWarnings();     break;
            case 8:
                manager.save(user);
                auth.save();
                std::cout << "\n  " << GREEN << BOLD
                          << "[>>] Goodbye, " << user.username << "! See you next time!"
                          << RESET << "\n\n";
                break;
            default:
                std::cout << "\n  " << RED << BOLD << "[!!] Invalid option. Choose 1-8." << RESET << "\n";
        }
    } while (choice != 8);
}

// =============================================
//  MAIN
// =============================================
int main(int argc, char* argv[]) {
    enableANSI();

    cxxopts::Options options("budget", "Personal Budget Manager");
    options.add_options()
        ("h,help",    "Show help")
        ("v,version", "Show version")
        ("u,user",    "Auto-login username", cxxopts::value<std::string>())
        ("p,pass",    "Auto-login password", cxxopts::value<std::string>());

    auto result = options.parse(argc, argv);

    if (result.count("help")) {
        std::cout << options.help() << "\n";
        return 0;
    }
    if (result.count("version")) {
        std::cout << "Personal Budget Manager v2.0\n";
        return 0;
    }

    printBanner();

    AuthManager auth;
    User* currentUser = nullptr;
    User guestHolder;

    if (result.count("user") && result.count("pass")) {
        std::string u = result["user"].as<std::string>();
        std::string p = result["pass"].as<std::string>();
        if (auth.login(u, p)) {
            currentUser = &auth.getUser(u);
            loadingBar("Auto-login...");
        } else {
            std::cout << "  " << RED << "[!!] Auto-login failed." << RESET << "\n";
        }
    }

    while (currentUser == nullptr) {
        if (!handleAuth(auth, currentUser, guestHolder)) {
            std::cout << "\n  Try again? (1=Yes / 0=No): ";
            int retry; std::cin >> retry;
            if (retry != 1) {
                std::cout << "\n  " << GREEN << "[>>] Goodbye!\n\n" << RESET;
                return 0;
            }
            printBanner();
        }
    }

    BudgetManager manager(currentUser->isGuest);
    manager.load(*currentUser);

    budgetMenu(manager, auth, *currentUser);

    return 0;
}