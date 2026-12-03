/* 
아이디어:
플로이드-워셜 알고리즘으로 전체 최소거리를 구합니다. 이제 각 점들까지의 거리를 O(1)로 접근 가능합니다.
이제 각 점들로 부터 가장 가까운 center까지의 거리를 구합니다.
center를 새로 만들 때, 가장 가까운 center가 가장 멀리 있는 점의 크기를 비교해서, 가장 멀리 있는 점의 거리가 최소가 되는 점을 찾습니다.
*/
#include <stdio.h>
#include <stdlib.h>
#define INF 1000000000

int min(int a, int b){
    if(a<b) return a;
    if(a>b) return b;
    return a;
}

int main(void){
    int n_center = 0, n_vertex = 0;
    if(scanf("%d %d",&n_center,&n_vertex) != 2){
        return -1;
    }
    int center[n_center];
    for(int i=0; i<n_center; i++){
        scanf("%d",&center[i]);
    }
    
    int weight[n_vertex][n_vertex];
    for(int i = 0; i<n_vertex; i++){
        for(int j=0; j<n_vertex; j++){
            if(i==j){
                weight[i][j] = 0;//자기 자신까지의 거리는 0
            }
            else{
                weight[i][j] = INF;//초기 가중치는 무한으로 초기화
            }
        }
    }
    int i,j,w;
    while(scanf("%d %d %d", &i, &j, &w) == 3){//edge 입력이 종료되는 조건이 명시되어 있지 않아서, EOF 만나면 종료하도록 설계했습니다.
        weight[i-1][j-1] = w;
        weight[j-1][i-1] = w;
    }
    //플로이드-워셜 알고리즘
    for(int k = 0; k<n_vertex; k++){
        for(int i =0; i<n_vertex; i++){
            for(int j=0; j<n_vertex; j++){
                if(weight[i][k]!= INF && weight[k][j] != INF){//INF 끼리 계산해서 overflow 일어나는 문제 예외처리
                    weight[i][j] = min(weight[i][j], weight[i][k] + weight[k][j]);
                }
            }
        }
    }

    int base[n_vertex];

    for (int i = 0; i < n_vertex; i++) {
        base[i] = INF;

        for (int j = 0; j < n_center; j++) {
            int c = center[j] - 1;

            base[i] = min(base[i], weight[i][c]);
        }
    }

    int best_location = -1;
    int best_dis = INF;
    for(int c=0; c<n_vertex; c++){
        int max_dis = 0;
        for(int i=0; i<n_vertex; i++){
            int nearest = min(base[i], weight[i][c]);//c에 center를 추가할 때 가장 가까운 center까지의 거리
            if(max_dis < nearest){//가장 가까운 center까지의 거리가 가장 큰 점을 찾기.
                max_dis = nearest;
            }
        }
        if(best_dis > max_dis){//지금까지 찾은 max_dis 중 가장 작은 max_dis를 찾기.
            best_dis = max_dis;
            best_location = c;
        }
    }
    printf("%d\n", best_location + 1);
    return 0;
}