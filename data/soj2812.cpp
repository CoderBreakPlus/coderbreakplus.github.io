// created time: 2026-12-28 10:50:44
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define mkp make_pair
#define pb emplace_back
#define popcnt __builtin_popcountll
const int mod = 998244353;
inline ll read(){
	ll x=0, f=1; int ch=getchar();
	while(ch<'0' || ch>'9') { if(ch=='-') f=-1; ch=getchar(); }
	while(ch>='0' && ch<='9') x=x*10+ch-'0', ch=getchar();
	return x*f;
}
inline int lg2(int x){ return 31^__builtin_clz(x); }
inline ll lg2(ll x){ return 63^__builtin_clzll(x); }
template<typename T>inline void addmod(T &x){ if(x >= mod) x -= mod; }
template<typename T>inline void chkmax(T &a,T b){ a=max(a,b); }
template<typename T>inline void chkmin(T &a,T b){ a=min(a,b); }
inline ll qpow(ll a,ll b){
	ll ans=1, base=a;
	while(b){
		if(b&1) ans=ans*base%mod;
		base=base*base%mod; b>>=1;
	}
	return ans;
}
inline ll INV(ll x){ return qpow(x, mod-2); }

int n,m,q,k;

vector<pair<int,int>> E[1000005],G[1000005];
int hd[1000005],vis[1000005];

int l[1000005][20],r[1000005][20],s[20][1000005];

void dfs(int x){
	s[k][x]=1;
	// cout<<x<<" "; 
	while(hd[x]<E[x].size()){
		auto [y,i]=E[x][hd[x]++];
		if(~vis[i])continue;
		vis[i]=k,dfs(y);
		break;
	}
}

void procedure(){
	n=read(),m=read(),q=read();

	for(int i=1;i<=m;i++){
		int u=read(),v=read();
		E[u].pb(v,i),G[v].pb(u,i);
	}
	memset(vis,-1,sizeof(vis));
	for(int x=1;x<=n;x++){
		while(hd[x]<E[x].size()){
			auto [y,i]=E[x][hd[x]++];
			if(~vis[i])continue;
			vis[i]=k, s[k][x]=1;
			// cout<<x<<" "; 
			dfs(y), ++k;
			// cout<<endl;
			assert(k<=20);
		}
	}
	for(int i=0;i<k;i++)for(int j=1;j<=n;j++)s[i][j]+=s[i][j-1];

	for(int x=n;x>=1;x--){
		memset(l[x],0x3f,sizeof(l[x]));
		for(auto [y,i]:E[x]){
			i=vis[i];
			for(int j=0;j<k;j++)chkmin(l[x][j],l[y][j]);
			chkmin(l[x][i],x);
		}
	}
	for(int x=1;x<=n;x++){
		memset(r[x],0xc0,sizeof(r[x]));
		for(auto [y,i]:G[x]){
			i=vis[i];
			for(int j=0;j<k;j++)chkmax(r[x][j],r[y][j]);
			chkmax(r[x][i],x);
		}
	}
	while(q--){
		int S=read(),L=read(),R=read(),T=read();
		bool flg=0;
		for(int i=0;i<k&&!flg;i++)if(s[i][R]==s[i][L-1]){
			flg=(l[S][i]<L&&R<r[T][i]);
		}
		puts(flg?"Yes":"No");
	}
}
int main(){
	#ifdef LOCAL
		assert(freopen("closing.in","r",stdin));
		assert(freopen("closing.out","w",stdout));
	#endif
	ll T=1;
	// math_init();
	while(T--) procedure();
	return 0;
}