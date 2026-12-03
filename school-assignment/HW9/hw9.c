/* 
구현 아이디어:
그라함 스캔
1. min y값 찾기. 같다면 x가 작은거
2.P_0와의 극각 계산 및 오름차순 정렬. 각도가 같을 경우 거리가 짧은 순.
3. 그라함 스캔
4. 마지막으로 stack에 추가된 두 점과 현재 점 ccw 검사
4-1. ccw일 경우 push
4-2. cw또는 직선일 경우, 현재 점과 ccw 생길 때까지 pop
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


typedef struct{
    double x;
    double y;
}Point;

Point pivot;

double euclidDistance(double x1, double y1, double x2, double y2){
    return sqrt((x1-x2) * (x1-x2) + (y1-y2) * (y1-y2));
}

double findTheta(Point p) {
    return atan2(p.y - pivot.y, p.x - pivot.x);//arctan 이용해서 theta 계산
}

int compare(const void *a, const void *b) {
    Point p1 = *(const Point *)a;
    Point p2 = *(const Point *)b;

    double left = findTheta(p1);
    double right = findTheta(p2);

    if (left > right) return 1;
    if (left < right) return -1;

    // 각도가 같다면 가까운 점부터 정렬
    double d1 = euclidDistance(
        pivot.x, pivot.y, p1.x, p1.y
    );

    double d2 = euclidDistance(
        pivot.x, pivot.y, p2.x, p2.y
    );

    if (d1 > d2) return 1;
    if (d1 < d2) return -1;

    return 0;
}

//ccw
double ccw(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}



int main(void){
    int n;
    //EOF 만나면 종료
    while(scanf("%d", &n) == 1){
        if(n <= 0) continue;
        Point p[n];
        for(int i=0; i<n; i++){
            if(scanf("%lf %lf", &p[i].x, &p[i].y) != 2){
                return 0;
            }
        }
        int min_index = 0;
        double min_value = p[min_index].y;
        for(int i=1; i<n; i++){
            if(p[i].y < min_value){
                min_value = p[i].y;
                min_index = i;
            }
            else if(p[i].y == min_value && p[i].x < p[min_index].x){//최소값이 중복될 경우 x값 작은거 찾기
                min_index = i;
            }
        }
        Point temp = p[0];
        p[0] = p[min_index];
        p[min_index] = temp;

        pivot = p[0];

        qsort(p + 1, n - 1, sizeof(Point), compare);

        int stack[n];
        int top = 0;

        stack[top++] = 0;
        //graham scan
        for(int i = 1; i<n; i++){
            //현재점과 cw 안생길 때까지 pop
            while((top >= 2) && ccw(p[stack[top-2]], p[stack[top-1]], p[i]) <= 0){
                top--;
            }

            stack[top++] = i;
        }

        double total = 0;
        double first = euclidDistance(p[stack[0]].x, p[stack[0]].y, 0, 0);;
        //둘레 유클리드 거리 구하기
        for(int i=0; i<top; i++){
            total += euclidDistance(p[stack[(i+1) % top]].x, p[stack[(i+1) % top]].y, p[stack[i % top]].x, p[stack[i % top]].y);
            //원점과 꼭짓점과의 거리 중 최솟값 찾기
            if(euclidDistance(p[stack[i]].x, p[stack[i]].y, 0, 0) < first){
                first = euclidDistance(p[stack[i]].x, p[stack[i]].y, 0, 0);
            }
        }
        total += 2 * first;
        printf("%.2f\n", total);
    }
    
    return 0;
}