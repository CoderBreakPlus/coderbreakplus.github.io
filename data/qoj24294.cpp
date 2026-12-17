// created time: 2026-11-28 
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

#define fi first
#define se second
#define pb emplace_back
inline ll read(){
	ll x=0,f=1; char ch=getchar();
	while(ch>'9'||ch<'0'){ if(ch=='-')f=-1; ch=getchar(); }
	while(ch>='0'&&ch<='9') x=x*10+ch-'0',ch=getchar();
	return x*f;
}
template<typename T>void chkmin(T &a,const T &b){ a=min(a,b); }
template<typename T>void chkmax(T &a,const T &b){ a=max(a,b); }
const int mod=1e9+7;
inline void addmod(int &x){ if(x>=mod)x-=mod; }
inline void upd(int &a,ull b){ a=(a+b)%mod; }

const int N=5000;
int n,p,a[N+5],f[N+5],g[N+5][2],dp[N+5];
int pw[25000005];
int sum[N+5];

void procedure(){
	n=read(),p=read();
	for(int i=1;i<=n;i++)a[i]=read();
	a[0]=a[n+1]=0;

	pw[0]=1;
	for(int i=1;i<=n*n;i++)pw[i]=(ull)pw[i-1]*p%mod;
	sum[0]=1;
	for(int i=1;i<=n;i++)addmod(sum[i]=sum[i-1]+pw[i]);

	memset(f,0,sizeof(f));
	memset(g,0,sizeof(g));
	g[0][0]=1;
	for(int N=0;N<=n;N++){
		int i=N;
		for(int j=0;j<i;j++){
			int prv=(ull)(g[j][0]+(ull)g[j][1]*(sum[i-1]+mod-sum[j]))%mod*f[i-j-1]%mod*pw[(i-j-1)*j]%mod;
			upd(g[i][0], prv*((ull)mod-sum[i]+sum[j]));
			addmod(g[i][1]+=mod-prv);
		}
		f[N]=0;

		for(int j=1;j<=N;j++){
			int prv=(ull)(g[j][0]+(ull)g[j][1]*(sum[N]+mod-sum[j]))%mod*f[N-j]%mod*pw[(N-j)*j]%mod;
			addmod(f[N]+=mod-prv);
		}
		if(N==0)f[N]=1;
	}
	memset(dp,0,sizeof(dp));
	dp[0]=1;
	for(int i=1;i<=n+1;i++){
		for(int j=0;j<i;j++){
			if(a[j] && j<=a[j] && a[j]<i) continue;
			if(a[i] && j<a[i] && a[i]<=i) continue;
			upd(dp[i],(ull)dp[j]*f[i-j-1]%mod*pw[a[i]]%mod*pw[(i-j-1)*j]);
		}
	}
	printf("%d\n",dp[n+1]);
}
int main(){
	ll c=read(),T=read();
	while(T--)procedure();
}