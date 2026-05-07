#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "contact.hpp"

// ── 열 너비 상수 ─────────────────────────────────────────────────────────────
constexpr int COL_ID    =  4;
constexpr int COL_NAME  = 12;
constexpr int COL_PHONE = 15;
constexpr int COL_EMAIL = 24;
constexpr int COL_MEMO  = 20;
constexpr int TABLE_WIDTH = COL_ID + COL_NAME + COL_PHONE + COL_EMAIL + COL_MEMO + 9;

// ── 유틸리티 ─────────────────────────────────────────────────────────────────

// UTF-8 문자열의 화면 표시 폭 계산 (한글 등 CJK는 2칸)
inline int display_width(const std::string& s) {
    int w = 0;
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = (unsigned char)s[i];
        if      (c < 0x80) { i += 1; w += 1; }
        else if (c < 0xE0) { i += 2; w += 1; }
        else if (c < 0xF0) { i += 3; w += 2; }
        else               { i += 4; w += 2; }
    }
    return w;
}

// 오른쪽 공백 패딩 (화면 폭 기준)
inline std::string pad(const std::string& s, int width) {
    int fill = width - display_width(s);
    return s + std::string(fill > 0 ? fill : 0, ' ');
}

// ── 테이블 출력 ──────────────────────────────────────────────────────────────

inline void print_line() {
    std::cout << std::string(TABLE_WIDTH, '-') << "\n";
}

inline void print_header() {
    print_line();
    std::cout << "| " << pad("ID",     COL_ID)
              << "| " << pad("이름",   COL_NAME)
              << "| " << pad("전화",   COL_PHONE)
              << "| " << pad("이메일", COL_EMAIL)
              << "| " << pad("메모",   COL_MEMO) << "|\n";
    print_line();
}

inline void print_row(const Contact& c) {
    std::cout << "| " << pad(std::to_string(c.id), COL_ID)
              << "| " << pad(c.name,  COL_NAME)
              << "| " << pad(c.phone, COL_PHONE)
              << "| " << pad(c.email, COL_EMAIL)
              << "| " << pad(c.memo,  COL_MEMO) << "|\n";
}

inline void print_contacts(const std::vector<Contact>& list) {
    if (list.empty()) {
        std::cout << "  데이터가 없습니다.\n";
        return;
    }
    print_header();
    for (const auto& c : list) print_row(c);
    print_line();
}

// ── 메인 메뉴 ────────────────────────────────────────────────────────────────

inline void print_menu() {
    std::cout << "\n"
              << "╔═══════════════════════════════╗\n"
              << "║   JSON 연락처 관리 시스템      ║\n"
              << "╠═══════════════════════════════╣\n"
              << "║  1. 추가  (Create)             ║\n"
              << "║  2. 전체  (Read All)           ║\n"
              << "║  3. ID 검색 (Read by ID)       ║\n"
              << "║  4. 검색  (Search)             ║\n"
              << "║  5. 수정  (Update)             ║\n"
              << "║  6. 삭제  (Delete)             ║\n"
              << "║  0. 종료                       ║\n"
              << "╚═══════════════════════════════╝\n";
}
