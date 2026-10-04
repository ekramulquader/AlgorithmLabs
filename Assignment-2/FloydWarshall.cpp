#include<iostream>
using namespace std;

#define N 4
#define INF 999999

int adj[N][N] = {
  {0, 10, 50, 30},
  {10, 0, 20, 25},
  {50, 20, 0, 15},
  {30, 25, 15, 0}
};

int dist[N][N];

void floydWarshall(){

  for(int i=0;i<N;i++)
    for(int j=0;j<N;j++)
      dist[i][j]=adj[i][j];

  for(int k=0;k<N;k++){
    for(int i=0;i<N;i++){
      for(int j=0;j<N;j++){

        int cost=dist[i][k]+dist[k][j];

        if(cost<dist[i][j])
          dist[i][j]=cost;
      }
    }
  }
}

int main(){

  floydWarshall();

  cout<<"Final Distance Matrix:"<<endl;

  for(int i=0;i<N;i++){
    for(int j=0;j<N;j++)
      cout<<dist[i][j]<<" ";

    cout<<endl;
  }

  return 0;
}