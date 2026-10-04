#include<iostream>
using namespace std;

#define N 4
#define INF 999999

int adj[N][N] = {
  {0, 4, 5, INF},
  {INF, 0, -2, 6},
  {INF, INF, 0, 3},
  {INF, INF, INF, 0}
};

int dist[N];

void bellmanFord(int start){

  for(int i=0;i<N;i++)
    dist[i]=INF;

  dist[start]=0;

  for(int k=1;k<=N-1;k++){

    for(int u=0;u<N;u++){
      for(int v=0;v<N;v++){

        if(adj[u][v]==INF)
          continue;

        if(dist[u]!=INF &&
           dist[u]+adj[u][v]<dist[v]){

          dist[v]=dist[u]+adj[u][v];
        }
      }
    }
  }

  // Check for negative cycle
  for(int u=0;u<N;u++){
    for(int v=0;v<N;v++){

      if(adj[u][v]==INF)
        continue;

      if(dist[u]!=INF &&
         dist[u]+adj[u][v]<dist[v]){

        cout<<"Negative Weight Cycle Found"<<endl;
        return;
      }
    }
  }
}

int main(){

  int start=0;

  bellmanFord(start);

  cout<<"Shortest Distances from City "
      <<start<<":"<<endl;

  for(int i=0;i<N;i++)
    cout<<dist[i]<<" ";

  cout<<endl;

  return 0;
}