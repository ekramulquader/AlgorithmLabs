#include<iostream>
using namespace std;

#define N 4
#define INF 999999

int adj[N][N] = {
  {0, 10, 15, 20},
  {10, 0, 35, 25},
  {15, 35, 0, 30},
  {20, 25, 30, 0}
};

int dp[1<<N][N];
int path[1<<N][N];

int tsp(int mask,int city,int n,int start){

  if(mask==(1<<n)-1)
    return adj[city][start];

  if(dp[mask][city]!=-1)
    return dp[mask][city];

  int ans=INF;

  for(int next=0;next<n;next++){

    if(mask & (1<<next))
      continue;

    int newMask=mask | (1<<next);

    int cost=adj[city][next]+tsp(newMask,next,n,start);

    if(cost<ans){
      ans=cost;
      path[mask][city]=next;
    }
  }

  return dp[mask][city]=ans;
}

void printPath(int mask,int city,int n,int start){

  cout<<city<<" ";

  if(mask==(1<<n)-1){
    cout<<start;
    return;
  }

  int next=path[mask][city];

  int newMask=mask | (1<<next);

  printPath(newMask,next,n,start);
}

int main(){

  int n=4;
  int start=0;

  for(int mask=0;mask<(1<<n);mask++)
    for(int city=0;city<n;city++){
      dp[mask][city]=-1;
      path[mask][city]=-1;
    }

  int answer=tsp(1<<start,start,n,start);

  cout<<"Minimum Cost: "<<answer<<endl;

  cout<<"Best Path: ";
  printPath(1<<start,start,n,start);
  cout<<endl;

  return 0;
}