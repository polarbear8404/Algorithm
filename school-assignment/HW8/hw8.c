/* 
구현 아이디어: 광선의 교점 개수로 판별.
경계값, 예외 케이스 처리.

선분 매개변수 표현 (x,y) = A + t(B-A)
p의 광선과 변이 교차하는 경우 검사 후 교차하는 경우에 교점의 x좌표 구하기.
p보다 오른쪽에 있는 교점 개수 세기.

경계값은 외적값으로 판별. 외적값이 0이면서 x,y좌표가 선분 범위 안에 들어올 경우 경계값.
*/
#include <stdio.h>

typedef struct{
    int x;
    int y;
}Point;

int cross(int x1, int y1, int x2, int y2){
    return (x1 * y2) - (y1 * x2);
}

int min(int a, int b){
    if(a<b) return a;
    if(a>b) return b;
    return a;
}

int max(int a, int b){
    if(a>b) return a;
    if(a<b) return b;
    return b;
}

int main(void){
    int n;
    scanf("%d", &n);
    Point polygon[n];
    Point p;
    for(int i=0; i<n; i++){
        scanf("%d %d", &polygon[i].x, &polygon[i].y);
    }
    scanf("%d %d", &p.x, &p.y);
    int count = 0;
    for(int i=0; i<n; i++){
        Point a = polygon[i];
        Point b = polygon[(i+1) % n];//마지막에 1번 점으로 돌아가기 위한 나머지 연산
        int c = cross(b.x - a.x, b.y - a.y, p.x - a.x, p.y - a.y);
        //경계값에 있는 경우
        if((p.x >= min(a.x, b.x)) && (p.x <= max(a.x, b.x)) && (p.y >= min(a.y, b.y)) && (p.y <= max(a.y, b.y)) && (c == 0)){
            printf("-1\n");
            return 0;
        }
        // 광선과 변의 교차 판정
        if ((a.y > p.y) != (b.y > p.y)) {//점 a,b가 광선의 높이 기준 다른 위치에 있는지 확인. 없다면 교차하지 않음
            //교점의 x좌표 구하기
            double x_intersection = a.x + (double)(p.y - a.y) * ((double)b.x - a.x) / ((double)b.y - a.y);

            //p보다 오른쪽에 있는 교점 개수 세기
            if (x_intersection > p.x) {
                count++;
            }
        }
    }
    printf("%d\n", count % 2);

    return 0;
}