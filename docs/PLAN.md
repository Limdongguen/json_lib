# 리팩토링 계획

## 이번 배치

### 1. 파일 구조 분리
- [x] `input.hpp` 신규 — `input_line`, `input_int` (main.cpp에서 분리)
- [x] `commands.hpp` 신규 — `cmd_*` 핸들러 (main.cpp에서 분리)
- [x] `main.cpp` → 부트스트랩(진입점)만 남김

### 2. Database API 개선
- [x] `update(int, string×2)` → `update(int, const Contact&)` 로 단순화
- [x] `find_by_id` const 오버로드 추가
- [x] `to_lower` 유틸리티 private 메서드로 추출 — `search()` 내 중복 제거

### 3. json.hpp 품질 개선
- [x] `escape_str`: `static` → `detail` 네임스페이스 + `inline` (multi-TU 안전)
- [x] `Database` 복사 생성자·대입 연산자 `delete` (파일 핸들을 가지는 클래스는 복사 금지)

---

## 추후 고려 사항

### 4. 안전성 강화
- [ ] `Contact::from_json` — 필드 타입 불일치 시 예외 대신 기본값 처리
- [ ] `json::Value::get_*()` — `bad_variant_access` 대신 진단 메시지 포함 예외
- [ ] `save()` 원자적 쓰기 — 임시 파일에 쓴 뒤 rename (쓰기 중 크래시 방지)

### 5. Database 인터페이스
- [ ] `find_by_id` 반환형 `Contact*` → `std::optional<std::reference_wrapper<Contact>>`
- [ ] `create()` 파라미터를 `Contact` 구조체로 통일 (`update`와 대칭)
- [ ] ID 재사용 방지 — 삭제된 ID를 재할당하지 않도록 next_id 영속화

### 6. 테스트
- [ ] `json.hpp` 파서 단위 테스트 (특수문자, 중첩 구조, 빈 배열/객체)
- [ ] `Database` CRUD 통합 테스트 (임시 파일 사용)
- [ ] `display_width` 유틸리티 테스트 (ASCII, 한글, 이모지 혼합)

### 8. Contact 필드 구성
- [x] `phone`, `memo` 필드 제거 — `id`, `name`, `email` 만 유지

### 7. 기능 확장
- [ ] 정렬 옵션 — 이름/ID 오름차순·내림차순
- [ ] 페이지네이션 — 목록이 많을 때 n건씩 표시
- [ ] CSV 내보내기 / 가져오기
- [ ] 필드 추가 — 생년월일, 그룹, 즐겨찾기 등 (phone/memo 제외)
