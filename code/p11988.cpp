// created time: 2026-12-05 07:36:04
#ifdef LOCAL
	#include"grader.cpp"
#endif
#ifndef LOCAL
	// 洛谷提交要求
	#include<vector>
	int query(std::vector<int>);
	void answer(int,int);
#endif
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define mkp make_pair
#define pb emplace_back
#define popcnt __builtin_popcountll
inline int lg2(int x){ return 31^__builtin_clz(x); }
inline ll lg2(ll x){ return 63^__builtin_clzll(x); }
template<typename T>inline void chkmax(T &a,T b){ a=max(a,b); }
template<typename T>inline void chkmin(T &a,T b){ a=min(a,b); }

int n,m;

vector<pair<int,int>>E[10005];
int u[10005],v[10005];
vector<vector<int>>e[10005];
int rt,mxs[10005],sz[10005],wh;
int vis[10005];

int mk[10005];
void findcent(int x,int f){
	sz[x]=1,mxs[x]=0;
	for(auto [y,i]:E[x])if(i!=f&&!vis[y]){
		findcent(y,i);
		sz[x]+=sz[y];
		chkmax(mxs[x],sz[y]);
	}
	chkmax(mxs[x],wh-sz[x]);
	if(rt==-1||mxs[x]<mxs[rt])rt=x;
}

vector<pair<int,int>> edge[2];
void color(int x,int f,int ok,vector<int>& arr,int col=0){
	mk[f]=1;
	arr[f]=((u[f]==x)^ok);
	for(auto [y,i]:E[x])if(i!=f&&!vis[y]){
		color(y,i,ok,arr,col);
		if(col)edge[col-1].pb(y,i);
	}
}

int mxd;
void divide(int x,int d){
	chkmax(mxd,d);
	vis[x]=1;
	vector<pair<int,int>>son;
	for(auto [y,i]:E[x])if(!vis[y])son.pb(y,i);

	if(son.empty())return;
	int k=0;
	while((1<<k)<(int)son.size())k++;
	k=max(k,1);

	if((int)e[d].size()<2*k)
		e[d].resize(2*k,vector<int>(m));
	for(int i=0;i<k;i++){
		for(int j=0;j<(int)son.size();j++)
			color(son[j].fi,son[j].se,(j>>i)&1,e[d][2*i]);
		for(int j=0;j<(int)son.size();j++)
			color(son[j].fi,son[j].se,((j>>i)&1)^1,e[d][2*i+1]);
	}
	int cur=wh;
	for(auto [y,i]:son){
		if(sz[y]>sz[x])wh=cur-sz[x];
		else wh=sz[y];
		rt=-1,findcent(y,i);
		divide(rt,d+1);
	}
}
void solve(int N,int M,vector<int> U,vector<int> V){
	n=N,m=M,mxd=0;
	assert(m==n-1);
	for(int i=0;i<m;i++){
		u[i]=U[i],v[i]=V[i];
		E[u[i]].pb(v[i],i),E[v[i]].pb(u[i],i);
	}
	wh=n,rt=-1;
	findcent(0,-1);
	divide(rt,0);

	vector<int> val;
	for(int i=0;i<=mxd&&val.empty();i++){
		for(auto v: e[i]){
			if(query(v)){
				val=v;
				break;
			}
		}
	}

	int L=0,R=(int)val.size()-2,ans=(int)val.size()-1;
	while(L<=R){
		int M=(L+R)>>1;
		vector<int>tmp=val;
		for(int i=0;i<=M;i++)tmp[i]^=1;

		if(query(tmp)){
			L=M+1;
		}else{
			ans=M,R=M-1;
		}
	}
	int x=u[ans],y=v[ans];
	if(val[ans])swap(x,y);

	// x->y
	fill(vis,vis+n,0);
	color(x,ans,1,val,1);
	color(y,ans,0,val,2);

	int ans1=x,ans2=y;
	{
		int L=0,R=(int)edge[0].size()-1;
		while(L<=R){
			int M=(L+R)>>1;
			vector<int>tmp=val;
			for(int i=0;i<=M;i++)tmp[edge[0][i].se]^=1;
			if(query(tmp)){
				L=M+1;
			}else{
				ans1=edge[0][M].fi;
				R=M-1;
			}
		}
	}
	{
		int L=0,R=(int)edge[1].size()-1;
		while(L<=R){
			int M=(L+R)>>1;
			vector<int>tmp=val;
			for(int i=0;i<=M;i++)tmp[edge[1][i].se]^=1;
			if(query(tmp)){
				L=M+1;
			}else{
				ans2=edge[1][M].fi;
				R=M-1;
			}
		}
	}
	answer(ans1,ans2);
}