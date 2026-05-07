#pragma once
#include <iostream>
#include "database.hpp"
#include "display.hpp"
#include "input.hpp"

inline void cmd_create(Database& db) {
    std::cout << "\n╔══ 새 연락처 추가 (Create) ══╗\n";
    std::string name  = input_line("  이름     : ");
    std::string phone = input_line("  전화번호  : ");
    std::string email = input_line("  이메일   : ");
    std::string memo  = input_line("  메모     : ");

    if (name.empty()) {
        std::cout << "  [오류] 이름은 필수 항목입니다.\n";
        return;
    }
    Contact c = db.create(name, phone, email, memo);
    std::cout << "  [완료] ID " << c.id << " 로 저장되었습니다.\n";
}

inline void cmd_read_all(const Database& db) {
    std::cout << "\n╔══ 전체 목록 (Read All) — " << db.count() << "건 ══╗\n";
    print_contacts(db.read_all());
}

inline void cmd_read_by_id(Database& db) {
    std::cout << "\n╔══ ID 검색 (Read by ID) ══╗\n";
    int id = input_int("  ID 입력: ");
    const Contact* c = db.find_by_id(id);
    if (!c) {
        std::cout << "  [오류] ID " << id << " 을(를) 찾을 수 없습니다.\n";
        return;
    }
    print_contacts({ *c });
}

inline void cmd_search(Database& db) {
    std::cout << "\n╔══ 키워드 검색 (Search) ══╗\n";
    std::string q = input_line("  검색어 (이름/전화/이메일/메모): ");
    if (q.empty()) { std::cout << "  검색어를 입력하세요.\n"; return; }
    auto result = db.search(q);
    std::cout << "  " << result.size() << "건 검색됨\n";
    print_contacts(result);
}

inline void cmd_update(Database& db) {
    std::cout << "\n╔══ 연락처 수정 (Update) ══╗\n";
    int id = input_int("  수정할 ID: ");
    const Contact* c = db.find_by_id(id);
    if (!c) {
        std::cout << "  [오류] ID " << id << " 을(를) 찾을 수 없습니다.\n";
        return;
    }
    std::cout << "  현재 값 (Enter 입력 시 변경하지 않음)\n";

    auto edit = [](const std::string& label, const std::string& cur) {
        std::cout << "  " << label << " [" << cur << "]: ";
        std::string s;
        std::getline(std::cin, s);
        return s.empty() ? cur : s;
    };

    Contact updated = *c;
    updated.name  = edit("이름    ", c->name);
    updated.phone = edit("전화번호", c->phone);
    updated.email = edit("이메일  ", c->email);
    updated.memo  = edit("메모    ", c->memo);

    db.update(id, updated);
    std::cout << "  [완료] ID " << id << " 이(가) 수정되었습니다.\n";
}

inline void cmd_delete(Database& db) {
    std::cout << "\n╔══ 연락처 삭제 (Delete) ══╗\n";
    int id = input_int("  삭제할 ID: ");
    const Contact* c = db.find_by_id(id);
    if (!c) {
        std::cout << "  [오류] ID " << id << " 을(를) 찾을 수 없습니다.\n";
        return;
    }
    print_contacts({ *c });
    std::string confirm = input_line("  정말 삭제하시겠습니까? (y/N): ");
    if (confirm != "y" && confirm != "Y") {
        std::cout << "  삭제가 취소되었습니다.\n";
        return;
    }
    db.remove(id);
    std::cout << "  [완료] ID " << id << " 이(가) 삭제되었습니다.\n";
}
