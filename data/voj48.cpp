// created time: 2026-11-25 07:16:02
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

const pair<ll,int> INF={-2e18,0};

int n,k,L,R,G;
int a[60005],b[60005],c[60005];
ll sa[60005],sb[60005],sc[60005];

pair<ll,int> f[60005],g[60005];

void upd(pair<ll,int> &A, const pair<ll,int> &B){
	if(A.fi==B.fi)addmod(A.se+=B.se);
	else if(A.fi<B.fi)A=B;
}
struct DS{
	pair<ll,int> ql[60005],sl[60005]; int tl;
	pair<ll,int> qr[60005],sr[60005]; int tr;
	void init(){
		tl=tr=0;
		sl[0]=sr[0]=INF;
	}
	void push_back(int i){
		qr[++tr]=g[i];
		upd(sr[tr]=sr[tr-1],qr[tr]);
	}
	void resolve(){
		tl=0;
		while(tr){
			ql[++tl]=qr[tr--];
			upd(sl[tl]=sl[tl-1],ql[tl]);
		}
	}
	void pop_front(){
		if(!tl)resolve();
		--tl;
	}
	pair<ll,int> get(){
		pair<ll,int> low=INF;
		if(tl>0) upd(low,sl[tl]);
		if(tr>0) upd(low,sr[tr]);
		return low;
	}
}D;
void procedure(){	
	n=read(),k=read(),L=read(),R=read(),G=read();
	for(int i=1;i<=n;i++)b[i]=read(),a[i]=read(),c[i]=read();
	
	for(int i=1;i<=n;i++)sb[i]=sb[i-1]+b[i];
	for(int i=0;i<=n;i++)sc[i]=sb[i]+c[i],sa[i]=-sb[i]+a[i+1];

	for(int i=0;i<=n;i++)f[i]=INF;
	f[0]={0,1};
	while(k--){
		for(int i=0;i<=n;i++){
			g[i]=INF;
			if(i)g[i]=g[i-1];
			if(i-G>=1)upd(g[i],f[i-G]);
		}
		for(int i=0;i<=n;i++) upd(g[i],f[0]);
		for(int i=0;i<=n;i++) g[i].fi+=sa[i];

		D.init();

		for(int i=0;i<=n;i++){
			f[i]=INF;

			if(i-L>=0)D.push_back(i-L);
			if(i-R-1>=0)D.pop_front();
			f[i]=D.get();

			// for(int j=L;j<=R&&i-j>=0;j++)
			// 	upd(f[i],g[i-j]);

			f[i].fi+=sc[i];
		}
	}
	pair<ll,int> ans=INF;
	for(int i=1;i<=n;i++)upd(ans,f[i]);

	if(ans.fi<-1e17)puts("Impossible");
	else printf("%lld %d\n",ans.fi,ans.se);
}
int main(){
	#ifdef LOCAL
		assert(freopen("test.in","r",stdin));
		assert(freopen("test.out","w",stdout));
	#endif
	ll T=1;
	// math_init();
	while(T--) procedure();
	return 0;
}