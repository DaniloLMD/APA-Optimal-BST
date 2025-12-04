#include <bits/stdc++.h>
using namespace std;

struct Optimal_BST{
    vector<pair<int,int>> nodes;
    vector<vector<int>> dp;
    vector<int> psum;
    int n;

    Optimal_BST(vector<pair<int,int>> v): nodes(v){
        n=nodes.size();
        sort(nodes.begin(), nodes.end());

        dp.resize(n);
        for(auto&x:dp)x.resize(n,-1);

        psum.resize(n+1,0);
        for(int i=1;i<=n;i++)psum[i]=psum[i-1]+nodes[i-1].second;
    }

    int soma(int l, int r){
        return psum[r+1] - psum[l];
    }

    int solve(int l, int r){
        if(l>r)return 0;
        int&ans=dp[l][r];
        if(ans!=-1)return ans;
        int ans=INT_MAX;
        for(int k=l;k<=r;k++){
            ans=min(ans, solve(l, k-1) + solve(k+1, r) + soma(l,r));
        }
        return ans;
    }

    int solve_iterativo(){
        if(!n)return 0;

        for(int i=0;i<n;i++){
            dp[i][i]=1;
            for(int j=0;j<i;j++)dp[i][j]=0;
        }

        for(int l=1;l<=n;l++){
            for(int i=0;i+l-1<n;i++){
                int j=i+l-1;
                dp[i][j]=INT_MAX;
                for(int r=i;r<=j;r++){
                    dp[i][j]=min(dp[i][j], (r? dp[i][r-1]:0) + ((r+1<n)?dp[r+1][j]:0) + soma(i,j));
                }
            }
        }

        return dp[0][n-1];
    }

    int query(){
        // int x = solve(0,n-1);
        // int y = solve_iterativo();
        // assert(x==y);
        return solve(0,n-1);
    }
};

mt19937 rng((int) chrono::steady_clock::now().time_since_epoch().count());

int main(){
    const int LIM = 500;
              //key, val
    vector<pair<int,int>>v(LIM);
    for(auto&[x,y]: v){
        x=rng()%LIM;
        y=rng()%LIM;
    }
    // vector<pair<int,int>> v = {{1, 100}, {2, 99}, {3, 98}}; //exemplo do slide

    cout<<"Chave\tFrequencia\n";
    for(auto [x,y]:v)cout<<x<<"\t"<<y<<"\n";
    cout<<endl;

    Optimal_BST bst(v);
    cout<<"Custo Mínimo: "<<bst.query()<<"\n";

    return 0;
}