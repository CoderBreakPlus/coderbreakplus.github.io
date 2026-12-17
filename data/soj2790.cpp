// created time: 2026-12-17 18:30:25
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define mkp make_pair
#define pb emplace_back
#define popcnt __builtin_popcountll
const int mod = 1e9+7;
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
inline void add(int &a,ull b){ a=(a+b)%mod; }

int n,a[505],f[505][505][2],g[505][505][2];

void procedure(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read();

	sort(a+1,a+n+1);
	f[0][0][0]=1;

	for(int i=1;i<=n;i++){
		if(i>1&&lg2(a[i])!=lg2(a[i-1])){
			memset(g,0,sizeof(g));

			if(lg2(a[i])-1==lg2(a[i-1])){
				for(int j=0;j<i;j++)
					for(int k=0;j+k<i;k++)for(int l=0;j+k+l<i&&k+l<2;l++)
						addmod(g[0][j][k+l]+=f[j][k][l]);
			}else{
				for(int j=0;j<i;j++)
					for(int k=0;j+k<2;k++)for(int l=0;j+k+l<2;l++)
						addmod(g[0][0][j+k+l]+=f[j][k][l]);
			}
		}else{
			memcpy(g,f,sizeof(g));
		}
		memset(f,0,sizeof(f));
		for(int j=0;j<i;j++)
			for(int k=0;j+k<i;k++)for(int l=0;j+k+l<i&&l<2;l++){
				addmod(f[j+1][k][l]+=g[j][k][l]); // new thing
				add(f[j][k][l],(ull)(j+k+l)*g[j][k][l]);
				if(k){
					add(f[j+1][k-1][l],(ull)k*g[j][k][l]);
					add(f[j][k-1][l],(ull)k*(j+k+l-1)%mod*g[j][k][l]);					
				}
			}

		// for(int j=0;j<=i;j++)
		// 	for(int k=0;j+k<=i;k++)for(int l=0;j+k+l<=i&&l<2;l++)if(f[j][k][l]){
		// 		cout<<i<<":"<<j<<","<<k<<","<<l<<" f="<<f[j][k][l]<<endl;
		// 	}
	}
	printf("%d\n",((ull)f[0][0][1]+f[0][1][0]+f[1][0][0])%mod);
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