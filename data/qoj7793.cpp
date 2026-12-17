// created time: 2026-12-17 16:56:05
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
const int N = 10005;
int n,qz[N];
ll w[N],g[N][N/2];

void procedure(){
	n=read();
	for(int i=1;i<=n;i++)
		qz[i]=qz[i-1]+(i&-i)-1;
	for(int i=1;i<=n;i++)w[i]=read();
	if(n==1){
		puts("0");
		return;
	}
	sort(w+1,w+n+1);
	for(int i=1;i<=n;i++)w[i]+=w[i-1];
	for(int i=1;i<=n;i++)memset(g[i],0x3f,sizeof(ll)*(n/2+1));

	for(int i=1;i<=n/2;i++)g[2*i][i]=0;
	for(int i=1;i<=n;i++){
		for(int j=i/2;j>=1;j--){
			if(i>2&&j>1)chkmin(g[i][j],g[i-2][j-1]);
			ll now=g[i][j]+w[i]+qz[2*j-1];
			if(i==n&&j==1){
				printf("%lld\n",now);
				return;
			}
			if(~j&1) chkmin(g[i][j/2],now-qz[j-1]);
			else chkmin(g[i+1][(j+1)/2],now-qz[j-1]);
		}
	}
}
int main(){
	#ifdef LOCAL
		assert(freopen("test.in","r",stdin));
		assert(freopen("test.out","w",stdout));
	#endif
	ll T=read();
	// math_init();
	while(T--) procedure();
	return 0;
}