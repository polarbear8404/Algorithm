/* 
구현 아이디어: 분할 정복 방식으로 구현
1. 재귀적으로 해결 가능
2. 우선 입력 받은 점을 x좌표 순으로 정렬.
3. dL, dR로 분할.
4. 경계값 검사할 때 y좌표 오름차순으로 정렬해야하기 때문에 미리 분할 과정에서 merge sort 수행. 시간복잡도 최적화 가능.
5. d = min(dL, dR) 중앙 값에서의 거리 차이가 d 보다 작은 점들을 경계에 포함.
6. 경계값 중에 거리가 d보다 작은 애들 탐색하면서 d 갱신
7. return d

시간 복잡도:
x좌표 정렬: O(nlogn)
closestPoint: (merge O(n) + 복사 O(n) + 경계값 검사 O(7n)) * 총 단계 O(logn) = O(nlogn)

total: O(nlogn)

*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct{
    long long x;
    long long y;
}Point;

double euclidDistance(long long x1, long long y1, long long x2, long long y2){
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

int compare(const void *a, const void *b){
    Point p1 = *(const Point *)a;
    Point p2 = *(const Point *)b;

    if(p1.x > p2.x) return 1;
    if(p1.x < p2.x) return -1;

    if(p1.y > p2.y) return 1;
    if(p1.y < p2.y) return -1;

    return 0;
}

double min(double a, double b){
    if(a>b) return b;
    if(a<b) return a;
    return a;
}

void merge(Point py[], int left, int mid, int right) {
    Point temp[right - left + 1];

    int i = left;
    int j = mid + 1;
    int k = 0;

    // 양쪽 배열을 y좌표 기준으로 병합
    while (i <= mid && j <= right) {
        if (py[i].y <= py[j].y) {
            temp[k++] = py[i++];
        } else {
            temp[k++] = py[j++];
        }
    }

    // 왼쪽에 남은 원소
    while (i <= mid) {
        temp[k++] = py[i++];
    }

    // 오른쪽에 남은 원소
    while (j <= right) {
        temp[k++] = py[j++];
    }

    // 원본 py에 복사
    for (int t = 0; t < k; t++) {
        py[left + t] = temp[t];
    }
}

double closestPair(Point px[], Point py[], int left, int right) {
    if (left >= right) {
        return INFINITY;
    }

    int mid = (left + right) / 2;

    double dL = closestPair(px, py, left, mid);
    double dR = closestPair(px, py, mid + 1, right);

    double d = min(dL, dR);

    // 양쪽 구간을 y좌표 기준으로 병합
    merge(py, left, mid, right);

    // 여기서 경계 검사
    long long midX = px[mid].x;
    Point strip[right - left +1];
    int count = 0;

    //경계 안에 들어오는 점들 복사
    for(int i=left; i<= right; i++){
        if(fabs((double)py[i].x - midX) < d){
            strip[count++] = py[i];
        }
    }

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count && j <= i + 7; j++) {
            //최솟값보다 크면 break
            if ((double)strip[j].y - strip[i].y >= d)
                break;

            double dist = euclidDistance(strip[i].x, strip[i].y, strip[j].x, strip[j].y);

            if (dist < d)
                d = dist;
        }
    }
    return d;
}


int main(void){
    int n;
    if(scanf("%d", &n) != 1){
        return -1;
    }

    Point px[n];
    Point py[n];
    for(int i=0; i<n; i++){
        if(scanf("%lld %lld", &px[i].x, &px[i].y) != 2) return -1;
    }
    qsort(px, n, sizeof(Point), compare);
    for(int i=0; i<n; i++){
        py[i] = px[i];
    }
    double d = closestPair(px, py, 0, n-1);

    if(d >= 10000){
        printf("Infinity\n");
        return 0;
    }

    printf("%.2f\n", d);


    return 0;
}