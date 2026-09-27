#include<iostream>
using namespace std;

#define BUFFER 100

void printParenthesis(int bracket[][BUFFER],int i,int j){
  if(i==j){
    cout<<char('A'+i-1);
    return;
  }

  cout<<"(";
  printParenthesis(bracket,i,bracket[i][j]);
  printParenthesis(bracket,bracket[i][j]+1,j);
  cout<<")";
}

int main(){
  int n;
  cin>>n;

  int p[n+1];
  for(int &x:p) cin>>x;

  int M[BUFFER][BUFFER] = {};
  int bracket[BUFFER][BUFFER] = {};

  for(int i=1;i<=n;i++)
    M[i][i]=0;

  for(int L=2;L<=n;L++){
    for(int i=1;i<=n-L+1;i++){
      int j=i+L-1;
      M[i][j]=999999;

      for(int k=i;k<j;k++){
        int cost=M[i][k]+M[k+1][j]+p[i-1]*p[k]*p[j];

        if(cost<M[i][j])
          M[i][j]=cost, bracket[i][j]=k;
      }
    }
  }

  cout<<M[1][n]<<endl;
  printParenthesis(bracket,1,n);

  return 0;
}