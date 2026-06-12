# Commit Convention

## 형식

```
<type>(<scope>): <subject>

[body]

[footer]
```

- **type**, **scope**, **subject** 는 필수
- **body**, **footer** 는 선택

---

## Type

| type | 설명 |
|------|------|
| `feat` | 새로운 기능 추가 |
| `fix` | 버그 수정 |
| `refactor` | 기능 변경 없는 코드 구조 개선 |
| `style` | 포매팅, 세미콜론 등 로직 무관 변경 |
| `docs` | 문서 추가·수정 (PLAN.md, CLAUDE.md 등) |
| `chore` | 빌드 설정, .vcxproj 등 프로덕션 코드 외 변경 |
| `test` | 테스트 코드 추가·수정 |

---

## Scope

MVC 계층 또는 파일 단위로 지정한다.

| scope | 대상 |
|-------|------|
| `common` | `Common/Types.h` |
| `model` | `Model/` 전체 |
| `order` | `Model/Order`, `OrderRepository` |
| `sample` | `Model/Sample` |
| `view` | `View/` 전체 |
| `controller` | `Controller/` 전체 |
| `main` | `main.cpp` |
| `build` | `.vcxproj`, 솔루션 파일 |
| `docs` | `docs/` 문서 파일 |

---

## Subject 규칙
- 타입은 항상 `[]`를 해서 작성하기, ex) `[feat]`
- 타입 작성 후 제목은 한 칸 띄우기
- 제목은 50자 이내로 작성
- 제목 끝에 마침표 사용 금지
- 제목은 명령문 형태로 작성 (예: "버그 수정" O, "버그를 수정했음" X)
- 본문의 길이는 제목을 넘지 않기
- 본문 작성 시 제목에서 한 칸 엔터치고 `-` 붙여서 작성하기
- 본문에는 **무엇을** 변경했는지보다 **왜** 변경했는지 작성
- 본문은 변경 이유가 제목만으로 충분하면 생략 가능
- git commit 시 항상 `-s` 옵션 사용하고 HEEJAE, KIM 이름으로 남길 것
- git config에서 
- name: HEEJAE,KIM, 
- user.email: kim60212@naver.com
---

## Body

- 무엇을 왜 변경했는지 설명 (어떻게는 코드로 충분)
- 72자 줄 바꿈
- subject와 한 줄 공백으로 구분

---

## Footer

| 키 | 용도 |
|----|------|
| `Closes #n` | 이슈 종료 |
| `Refs #n` | 이슈 참조 |
| `BREAKING CHANGE:` | 하위 호환 깨지는 변경 설명 |

---

## 전체 예시

```
feat(order): 주문 상태 전이 유효성 검사 추가

PENDING → COMPLETED 직접 전이를 막기 위해
Order::canTransitionTo() 메서드를 도입.
유효하지 않은 전이 시도 시 invalid_argument를 던진다.

Closes #12
```

```
chore(build): Order, Sample 소스 파일 vcxproj에 등록

Phase 2 구현 완료 후 빌드 대상에 추가.
```

```
docs(docs): COMMIT_CONVENTION.md 작성
```

---

## 브랜치 네이밍 (참고)

```
feat/order-register       기능 개발
fix/controller-null-check 버그 수정
refactor/model-status     리팩토링
docs/plan-update          문서 작업
```
