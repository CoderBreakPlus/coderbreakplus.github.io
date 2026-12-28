// created time: 2026-12-28 08:09:59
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

int n,m,k,f;
bool vis[100005];

vector<pair<int,int>>E[100005];
int lc[400005],rc[400005],id[400005],cnt;

vector<int> f0[400005],f1[400005];
vector<pair<int,int>> g0[400005],g1[400005];

int build(int x,int fa){
	vector<int> seq;
	for(auto [y,i]:E[x])if(y!=fa){
		int w=build(y,x);
		lc[y]=w,id[y]=i,seq.pb(y);
	}
	if(seq.empty()) return ++cnt;

	function<int(int,int)> build=[&](int l,int r)->int{
		if(l==r) return seq[l];
		int mid=(l+r)>>1, p=++cnt;
		lc[p]=build(l,mid),rc[p]=build(mid+1,r);
		return p;
	};
	return build(0,seq.size()-1);
}
const int INF = 1e9;
bool judge(int x){ return 0<=x&&x<n; }
int chk;
void treedp(int x){
	int l=lc[x],r=rc[x];
	if(!l){
		f0[x]={0},f1[x]={0};
		return;
	}
	treedp(l);
	if(!r){
		int sz=min((int)f0[l].size()+1,chk+1);
		f0[x]=vector<int>(sz,INF),f1[x]=vector<int>(sz,-INF);
		g0[x].resize(sz),g1[x].resize(sz);
		for(int i=0;i<f0[l].size();i++)if(judge(f0[l][i])){
			// add edge
			if(id[x]&&i+1<sz){
				if(f0[x][i+1]>f0[l][i]+1) f0[x][i+1]=f0[l][i]+1,g0[x][i+1]={i,1};
				if(f1[x][i+1]<f1[l][i]+1) f1[x][i+1]=f1[l][i]+1,g1[x][i+1]={i,1};
			}
			// !add edge
			if(!vis[id[x]]){
				int j=(i+1)-((i+1)&1);
				if(j<sz){
					if(f0[x][j]>f0[l][i]) f0[x][j]=f0[l][i],g0[x][j]={i,0};
					if(f1[x][j]<f1[l][i]) f1[x][j]=f1[l][i],g1[x][j]={i,0};
				}
			}
		}
	}else{
		treedp(r);

		int sl=f0[l].size()-1,sr=f0[r].size()-1;
		int ss=min(sl+sr-(sl&sr&1),chk);

		f0[x]=vector<int>(ss+1,INF),f1[x]=vector<int>(ss+1,-INF);
		g0[x].resize(ss+1),g1[x].resize(ss+1);

		for(int i=0;i<=sl;i++)if(judge(f0[l][i])){
			for(int j=0;j<=sr;j++)if(judge(f0[r][j])){
				int k=i+j-(i&j&1);
				if(k<=chk){
					if(f0[x][k]>f0[l][i]+f0[r][j]) f0[x][k]=f0[l][i]+f0[r][j],g0[x][k]={i,j};
					if(f1[x][k]<f1[l][i]+f1[r][j]) f1[x][k]=f1[l][i]+f1[r][j],g1[x][k]={i,j};
				}
			}
		}
	}
}

bool ans0[100005],ans1[100005];
vector<int> add,del;

void getans(int x,int i0,int i1){
	int l=lc[x],r=rc[x];
	if(!l) return;
	if(!r){
		auto [j0,a0]=g0[x][i0];
		auto [j1,a1]=g1[x][i1];
		ans0[id[x]]=a0,ans1[id[x]]=a1;
		getans(l,j0,j1);
		return;
	}
	auto [j0,k0]=g0[x][i0];
	auto [j1,k1]=g1[x][i1];
	getans(l,j0,j1),getans(r,k0,k1);
}

namespace brute{
	bool ok[100005],vis[100005];
	int dp[100005][2];

	void dfs(int x,int fa){
		vis[x]=1;

		dp[x][0]=0, dp[x][1]=1;
		for(auto [y,i]: E[x])if(ok[i]&&y!=fa){
			dfs(y,x);
			dp[x][1]+=dp[y][0];
			dp[x][0]+=max(dp[y][0],dp[y][1]);
		}
	}
	int calc(int x){
		memcpy(ok,ans0,sizeof(ok));
		memset(vis,0,sizeof(vis));

		for(int i=0;i<x;i++)ok[add[i]]^=1,ok[del[i]]^=1;
		int ret=0;
		for(int i=1;i<=n;i++)if(!vis[i]){
			dfs(i,0);
			ret+=max(dp[i][0],dp[i][1]);
		}
		return n-ret;
	}
}
void procedure(){
	n=cnt=read(),m=read(),k=read(),f=read();
	if(n==1){
		puts("Yes\n");
		return;
	}
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		E[u].pb(v,i),E[v].pb(u,i);
	}
	while(f--)vis[read()]=1;

	int rt=build(1,0);
	lc[1]=rt;

	chk=2*k+1;
	treedp(1);


	if(2*k>=f0[1].size()){
		puts("No");
		return;
	}
	int i0=2*k, i1=2*k;

	if(!(f0[1][i0]<=m&&m<=f1[1][i1])){
		puts("No");
		return;
	}
	getans(1,i0,i1);
	int e0=f0[1][i0],e1=f1[1][i1];
	for(int i=1;i<n;i++){
		if(!ans0[i]&&e0<m){
			ans0[i]=1;
			e0++;
		}
		if(ans1[i]&&!vis[i]&&e1>m){
			ans1[i]=0;
			e1--;
		}
	}
	for(int i=1;i<n;i++){
		if(ans0[i]&&!ans1[i])del.pb(i);
		if(!ans0[i]&&ans1[i])add.pb(i);
	}

	int L=0,R=add.size(),vL=brute::calc(L),vR=brute::calc(R),ans=-1;
	assert(vL>=k&&k>=vR);

	if(vL==k)ans=L;
	else if(vR==k)ans=R;
	else{
		while(L+1<R){
			int M=(L+R)>>1,vM=brute::calc(M);
			if(vM==k){ ans=M;break; }
			if((ll)(vL-k)*(k-vM)>=0)
				R=M,vR=vM;
			else
				L=M,vL=vM;
		}
	}

	puts("Yes");

	assert(~ans&&brute::calc(ans)==k);
	for(int i=1;i<n;i++) if(brute::ok[i]) printf("%d ",i);
	puts("");
}
int main(){
	#ifdef LOCAL
		assert(freopen("match.in","r",stdin));
		assert(freopen("match.out","w",stdout));
	#endif
	ll T=1;
	// math_init();
	while(T--) procedure();
	return 0;
}
