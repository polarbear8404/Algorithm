/* 
구현 아이디어:
1. 확장 유클리드 수행.
2. 1에서 나온 해를 바탕으로 문제 조건을 만족하는 x, y 찾기.

i) 1에서 나온 결과가 x <= y인 경우
확장 유클리드로 구한 해가 x <= y를 만족하는 경우 그대로 출력
ii)1에서 나온 결과가 x > y인 경우
x = x' + (b/d)k
y = y' - (a/d)k
를 이용해서 x, y 구하기.
k가 작아질수록 x는 감소하고, y는 증가하므로 k = -1부터 1씩 감소시키면서 찾기.
처음으로 x <= y를 만족하는 순간 최소해 조건도 만족.

*/
#include <stdio.h>

//d, x, y 구조체 정의
typedef struct{
    long long d;
    long long x;
    long long y;
}Result;

//확장 유클리드 알고리즘
Result extended_Euclid(long long a, long long b){
    if(b == 0){
        return (Result){a, 1, 0};
    }
    else{
        Result r = extended_Euclid(b, a % b);
        return (Result){r.d, r.y, r.x - (a/b)*r.y};
    }
}

int main(void){
    long long a, b;
    //EOF 만나면 종료
    while(scanf("%lld %lld", &a, &b) == 2){
        Result r = extended_Euclid(a, b);
        //x <= y 인 경우 이미 최소해 조건을 만족하기 때문에 그대로 출력
        if(r.x <= r.y){
            printf("%lld %lld %lld\n", r.x, r.y, r.d);
        }
        // x > y인 경우 일반해에서 k를 음수 방향으로 이동
        else{
            long long k = -1;
            while(r.x > r.y){
                r.x = r.x + (b / r.d) * k;
                r.y = r.y - (a / r.d) * k;
            }
            printf("%lld %lld %lld\n", r.x, r.y, r.d);
        }
    }

    return 0;
}