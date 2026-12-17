// created time: 2026-11-28 
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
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

void procedure(){
	ll a=read(),b=read();
	if(a==b){
		printf("%lld\n",a);
		return;
	}
	ll d=max(a-b,b-a),ans=2e18;

	auto upd=[&](ll w){
		ll x=(a+w-1)/w*w-a;
		chkmin(ans,(a+x)*(b+x)/w);
	};
	for(ll i=1;i*i<=d;i++)if(d%i==0){
		upd(i);
		if(i!=d/i)upd(d/i);
	}
	printf("%lld\n",ans);
}
int main(){
	ll c=read(),T=read();
	while(T--)procedure();
}