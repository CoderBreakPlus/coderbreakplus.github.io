// created time: 2026-11-25 13:19:18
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

const int N = 500000;
int fac[N+5],inv[N+5];
void math_init(){
	fac[0]=inv[0]=1;
	for(int i=1;i<=N;i++) fac[i]=1ll*fac[i-1]*i%mod;
	inv[N]=qpow(fac[N],mod-2);
	for(int i=N-1;i>=1;i--) inv[i]=1ll*inv[i+1]*(i+1)%mod;
}
inline int binom(int x,int y){
	if(x<0 || y<0 || x<y) return 0;
	return 1ll*fac[x]*inv[y]%mod*inv[x-y]%mod;
}
inline int perm(int x,int y){
	if(x<0 || y<0 || x<y) return 0;
	return 1ll*fac[x]*inv[x-y]%mod;
}

int n,k0,k1,a[100005],c[100005];
int mu[1000005];
int g0[1000005],g1[1000005],f[1000005];

void procedure(){
	n=read(),k0=read(),k1=read();
	int now=0;
	for(int i=1;i<=n;i++){
		a[i]=read(),c[i]=read();
		now=__gcd(now,a[i]);
	}
	if(c[1])k1--; else k0--;
	if(k0<0||k1<0){
		puts("0");
	}
	for(int i=1;i<=n;i++)a[i]/=now;

	int out=0;
	for(int i=1;i<=a[1];i++)if(a[1]%i==0&&mu[i]){
		int res=0,c0=0,c1=0;
		for(int j=2;j<=n;j++){
			if(a[j]%i) res=__gcd(res,a[j]);
			else c0+=(c[j]==0),c1+=(c[j]==1);
		}
		// cout<<"i="<<i<<": "<<res<<" "<<c0<<" "<<c1<<endl;
		c0-=k0,c1-=k1;
		if(c0<0||c1<0)continue;

		int ans=0;
		if(c0==0&&c1==0){
			ans=1;
		}else{
			auto brute_solve=[&](){
				memset(g0,0,sizeof(g0));
				memset(g1,0,sizeof(g1));

				int mx=0;
				for(int j=2;j<=n;j++){
					if(a[j]%i==0){
						int val=__gcd(a[j],res);
						chkmax(mx,val);
						if(c[j]==0) g0[val]++;
						else g1[val]++;			
					}
				}
				for(int j=1;j<=mx;j++){
					for(int k=2*j;k<=mx;k+=j){
						g0[j]+=g0[k],g1[j]+=g1[k];
					}
					f[j]=(ull)binom(g0[j],c0)*binom(g1[j],c1)%mod;
				}
				for(int j=mx;j>=1;j--)
					for(int k=2*j;k<=mx;k+=j)
						addmod(f[j]+=mod-f[k]);
				return f[1];
			};
			ans=brute_solve();
			// if(!res){
			// 	brute_solve();
			// }else{
			// 	brute_solve();
			// }
		}
		// cout<<"i="<<i<<" ans="<<ans<<endl;
		out=(out+(ull)(mu[i]+mod)*ans)%mod;
	}
	printf("%lld\n",out);
}
int main(){
	#ifdef LOCAL
		assert(freopen("test.in","r",stdin));
		assert(freopen("test.out","w",stdout));
	#endif
	mu[1]=1;
	for(int i=1;i<=1e6;i++)
		for(int j=2*i;j<=1e6;j+=i)mu[j]-=mu[i];

	ll T=1;
	math_init();
	while(T--) procedure();
	return 0;
}