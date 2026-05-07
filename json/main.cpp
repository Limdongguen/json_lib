#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include <iostream>
#include "commands.hpp"

static const std::string DB_FILE = "contacts.json";

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    Database db(DB_FILE);
    std::cout << "데이터 파일: " << DB_FILE
              << "  (" << db.count() << "건 로드됨)\n";

    while (true) {
        print_menu();
        int choice = input_int("선택 >> ");
        switch (choice) {
            case 1: cmd_create(db);     break;
            case 2: cmd_read_all(db);   break;
            case 3: cmd_read_by_id(db); break;
            case 4: cmd_search(db);     break;
            case 5: cmd_update(db);     break;
            case 6: cmd_delete(db);     break;
            case 0:
                std::cout << "\n종료합니다. 감사합니다.\n";
                return 0;
            default:
                std::cout << "  잘못된 선택입니다. 0~6 중에서 선택하세요.\n";
        }
    }
}
