#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

int solution(vector<string> want, vector<int> number, vector<string> discount) {
    int answer = 0;
    unordered_map<string, int> wants;
    for (int i = 0; i < want.size(); i++) {
		wants[want[i]] = number[i];
    }
    unordered_map<string, int> current_discount;
    for (int i = 0; i < 10; i++) {
        current_discount[discount[i]]++;
    }

    for (int i = 0; i <= discount.size() - 10; i++) {
        bool is_match = true;
        for (int j = 0; j < want.size(); j++) {
            if (current_discount[want[j]] < wants[want[j]]) {
                is_match = false;
                break;
            }
        }
        if (is_match) answer++;
        if (i + 10 < discount.size()) {
            current_discount[discount[i]]--;
            current_discount[discount[i + 10]]++;
		}
    }
    return answer;
}

// 일단 want자체를 기준으로 순회하면 느리다(string이니까).
// 그리고 number의 합이 10초과시 불가능이므로 0반환
// 아 일단 회원자격의 기한은 10일이므로 확인할 순회는 10일치, FIFO(큐)로 비교하면 될듯하다.
// map을 사용할 수는 있다.
// 복잡하게 하지 않고 할인 목록을 벡터로 관리하고 wants와 비교해서 벡터가 크면 1 적으면 무시 해도 되겠다.
// 제한 사항의 number설명에서 합은 10이라고 명시되어 있으므로 해당 예외는 생각할 필요가 없었다.