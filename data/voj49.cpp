// created time: 2026-11-25 08:47:39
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

ll n,m,P;
vector<pair<ll,pair<ll,ll>>>E[800005];
vector<ll>G[800005];

pair<ll,ll> dis[800005];
bool vis[800005];

int dp[800005],ind[800005];

pair<ll,ll> merge(pair<ll,ll> A,pair<ll,ll> B){
	return {A.fi+B.fi,A.se+B.se};
}
void procedure(){
	n=read(),m=read(),P=read();
	for(int i=1;i<=m;i++){
		ll u=read(),v=read(),w=read();
		E[u].push_back({v,{w,1}});
		E[v+n].push_back({u+2*n,{w,1}});
		E[v+2*n].push_back({u+2*n,{w,1}});
		E[u+3*n].push_back({v+3*n,{w,1}});
	}	
	for(int i=1;i<=n;i++)E[i].push_back({i+n,{P,0}}),E[i+2*n].push_back({i+3*n,{0,0}});

	{
		priority_queue<pair<pair<ll,ll>,ll>>q;
		for(int i=1;i<=4*n;i++)dis[i]={1e18,1e18};
		dis[1]={0,0};
		q.push({dis[1],1});

		while(!q.empty()){
			ll x=q.top().se;q.pop();
			if(vis[x])continue;
			vis[x]=1;
			for(auto [y,w]:E[x])if(dis[y]>merge(dis[x],w)){
				dis[y]=merge(dis[x],w);
				q.push({{-dis[y].fi,-dis[y].se},y});
			}
		}
	}

	for(int i=1;i<=4*n;i++)
		for(auto [j,w]:E[i]){
			if(merge(dis[i],w)==dis[j]) G[i].pb(j),ind[j]++;
			// cout<<"add "<<i<<"->"<<j<<endl;
		}

	queue<int>q;q.push(1);
	dp[1]=1;

	// int x;
	while(!q.empty()){
		int x=q.front();q.pop();
		// cout<<"find "<<x<<" dp="<<dp[x]<<endl;
		for(int y:G[x]){
			addmod(dp[y]+=dp[x]);
			ind[y]--;
			if(!ind[y])q.push(y);
		}
	}

	int ans=dp[n];


	if(dis[n]==dis[4*n]){
		addmod(ans+=dp[4*n]);
	}
	else if(dis[n]>dis[4*n])ans=dp[4*n];

	auto [x,y]=min(dis[n],dis[4*n]);
	if(x>1e17)puts("Impossible");
	else 
	printf("%lld %lld %d\n",x,y,ans);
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