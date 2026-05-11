#include <iostream>
#include <vector>
#include <string>

using namespace std;

// 1. 상품 클래스 정의
class Product {
public:
  string name;
  int price;
  int quantity;

  // 생성자: 객체를 만들 때 바로 값을 채워넣음
  Product(string n, int p, int q) {
    name = n;
    price = p;
    quantity = q;
  }

  // 개별 상품 정보를 형식에 맞춰 출력하는 메서드
  void printInfo() {
    int sum = price * quantity;
    cout << "- " << name << " [" << quantity << "개] : "
      << sum << "원 (단가: " << price << "원)" << endl;
  }
};

int main() {
  // 포인터 방식의 벡터 선언 (동적 할당 활용)
  vector<Product*> cart;          // 장바구니
  vector<Product*> orderHistory;  // 전체 결제 내역
  int menu;

  while (true) {
    cout << "\n======== 쇼핑몰 장바구니 시스템 ========" << endl;
    cout << "1. 장바구니 담기" << endl;
    cout << "2. 장바구니 목록 보기" << endl;
    cout << "3. 결제하기" << endl;
    cout << "4. 전체 결제 내역 확인" << endl;
    cout << "5. 프로그램 종료" << endl;
    cout << ">> 메뉴 선택 : ";
    cin >> menu;

    if (menu == 1) {
      string name;
      int price, quantity;

      cout << "\n[장바구니 담기]" << endl;
      cout << "상품 이름 : "; cin >> name;
      cout << "가격 : "; cin >> price;
      cout << "수량 : "; cin >> quantity;

      // 필수 요구사항: new 연산자로 객체 동적 생성
      Product* newItem = new Product(name, price, quantity);
      cart.push_back(newItem);
      cout << "상품 추가 완료했습니다." << endl;

    }
    else if (menu == 2) {
      cout << "\n-------- [장바구니 목록] --------" << endl;

      if (cart.empty()) {
        cout << "(장바구니에 담긴 상품이 없습니다.)" << endl;
      }
      else {
        for (int i = 0; i < cart.size(); i++) {
          cart[i]->printInfo(); // 클래스 메서드 호출
        }
      }
      cout << "--------------------------------" << endl;

    }
    else if (menu == 3) {
      if (cart.empty()) {
        cout << "\n장바구니에 담긴 상품이 없습니다." << endl;
      }
      else {
        int totalPrice = 0;
        cout << "\n-------- [결제 상세 내역] --------" << endl;
        for (int i = 0; i < cart.size(); i++) {
          cart[i]->printInfo();
          totalPrice += (cart[i]->price * cart[i]->quantity);
        }
        cout << "--------------------------------" << endl;
        cout << "최종 결제 금액 : " << totalPrice << "원" << endl;

        char confirm;
        cout << "결제하시겠습니까? (Y/N) : ";
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
          // 장바구니의 주소들을 결제 내역 벡터로 복사
          for (int i = 0; i < cart.size(); i++) {
            orderHistory.push_back(cart[i]);
          }
          cart.clear(); // 장바구니는 비우지만, 데이터는 orderHistory에 유지됨
          cout << "결제가 완료되었습니다. 장바구니를 비웁니다." << endl;
        }
        else {
          cout << "결제가 취소되었습니다." << endl;
        }
      }

    }
    else if (menu == 4) {
      cout << "\n[주문 상세 내역]" << endl;
      if (orderHistory.empty()) {
        cout << "(결제 내역이 없습니다.)" << endl;
      }
      else {
        for (int i = 0; i < orderHistory.size(); i++) {
          orderHistory[i]->printInfo();
        }
      }

    }
    else if (menu == 5) {
      cout << "\n프로그램을 종료합니다." << endl;
      break;

    }
    else {
      // 1~5 이외의 번호 입력 시 안내 문구
      cout << "잘못된 번호입니다. 1~5 사이만 입력해주세요." << endl;
    }
  }

  // 프로그램 종료 전 delete 연산자로 메모리 해제
  // cart와 orderHistory가 공유하는 실제 객체들을 모두 삭제
  for (int i = 0; i < cart.size(); i++) delete cart[i];
  for (int i = 0; i < orderHistory.size(); i++) delete orderHistory[i];

  return 0;
}