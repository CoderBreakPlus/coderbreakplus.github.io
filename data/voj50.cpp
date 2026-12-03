// created time: 2026-11-25 09:52:32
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
int n,m,q,a[100005],dep[100005],fa[100005],dfn[100005],idfn[100005],son[100005],sz[100005],tp[100005],tim;
vector<int>E[100005];

vector<pair<int,int>>cov;
void dfs(int x,int fa){
	sz[x]=1,::fa[x]=fa,dep[x]=dep[fa]+1;
	for(int y:E[x])if(y!=fa){
		dfs(y,x);
		sz[x]+=sz[y];
		if(sz[y]>sz[son[x]])son[x]=y;
	}
}
void dfs2(int x,int t){
	idfn[dfn[x]=++tim]=x,tp[x]=t;
	if(son[x]) dfs2(son[x],t);
	for(int y:E[x])if(y!=fa[x]&&y!=son[x])
		dfs2(y,y);
}

int op[300005],A[300005],B[300005];
ll ans[300005];
vector<pair<int,int>>qry[300005];

int tmp[10000005],qz[100005],cnt;

struct BIT{
	ll c[100005];
	void upd(int x,ll w){
		while(x<=n){
			c[x]+=w;
			x+=(x&-x);
		}
	}
	ll qry(int x){
		ll ret=0;
		while(x){
			ret+=c[x];
			x-=(x&-x);
		}
		return ret;
	}
}bit,bit2;

void solve(int l,int r,vector<int> S){
	if(S.empty())return;
	if(l==r){
		for(int i: S)if(op[i]==2){
			ans[i]+=(ll)A[i]*l,A[i]=0;
		}
		return;
	}
	// cout<<"solve "<<l<<" "<<r<<" ";
	// for(int i: S) cout<<i<<","; cout<<endl;

	int mid=(l+r)>>1;

	vector<int>L,R;

	for(int i: S){
		if(op[i]==1){
			if(A[i]<=mid){
				int x=abs(B[i]);
				if(B[i]<0) bit.upd(x,-1),bit2.upd(x,-A[i]);
				else bit.upd(x,1),bit2.upd(x,A[i]);
				L.pb(i);
			}else
				R.pb(i);
		}else{
			int sum=0;
			ll sum2=0;
			for(auto [l,r]: qry[i]){
				sum+=bit.qry(r)-bit.qry(l-1);
				sum2+=bit2.qry(r)-bit2.qry(l-1);
			}
			if(sum<A[i]){
				A[i]-=sum,ans[i]+=sum2;
				R.pb(i);
			}else{
				L.pb(i);
			}
		}
	}
	for(int i: S)if(op[i]==1){
		if(A[i]<=mid){
			int x=abs(B[i]);
			if(B[i]<0) bit.upd(x,1),bit2.upd(x,A[i]);
			else bit.upd(x,-1),bit2.upd(x,-A[i]);
		}
	}
	solve(l,mid,L),solve(mid+1,r,R);
}
void procedure(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)a[i]=read();

	for(int i=1;i<n;i++){
		int u=read(),v=read();
		E[u].pb(v),E[v].pb(u);
	}
	dfs(1,0);dfs2(1,1);

	// for(int i=1;i<=n;i++) cout<<idfn[i]<<" "; cout<<endl;

	vector<int> all;
	for(int i=1;i<=n;i++)
		op[++q]=1,A[q]=a[i],B[q]=dfn[i],all.pb(q);

	while(m--){
		int o=read();
		if(o==1){
			int x=read(),w=read();
			op[++q]=1,A[q]=a[x],B[q]=-dfn[x],all.pb(q);
			op[++q]=1,A[q]=a[x]=w,B[q]=dfn[x],all.pb(q);
		}else{
			int s=read(),h=read(),k=read();
			op[++q]=2,A[q]=k;

			cnt=0; vector<pair<int,int>>vec;
			auto add=[&](int x,int y){
				// cout<<"add "<<x<<" "<<y<<endl;
				tmp[++cnt]=x,tmp[++cnt]=y+1;
				vec.pb(x,y);
			};
			while(s--){
				int x=read(),y=read();
				while(tp[x]!=tp[y]){
					if(dep[tp[x]]<dep[tp[y]])swap(x,y);
					add(dfn[tp[x]],dfn[x]); x=fa[tp[x]];
				}
				if(dfn[x]>dfn[y])swap(x,y);
				add(dfn[x],dfn[y]);
			}

			sort(tmp+1,tmp+cnt+1);
			cnt=unique(tmp+1,tmp+cnt+1)-(tmp+1);

			for(auto [l,r]: vec){
				l=lower_bound(tmp+1,tmp+cnt+1,l)-tmp;
				r=lower_bound(tmp+1,tmp+cnt+1,r+1)-tmp;
				qz[l]++,qz[r]--;
			}
			int sum=0;
			for(int i=1;i<cnt;i++){
				qz[i]+=qz[i-1];
				if(qz[i]==h){
					qry[q].pb(tmp[i],tmp[i+1]-1);
					sum+=tmp[i+1]-tmp[i];
				}
			}
			if(sum<k){
				ans[q]=-1e18;
			}else{
				// for(auto [l,r]:qry[q]) cout<<l<<"->"<<r<<" "; cout<<endl;
				all.pb(q);
				A[q]=k;
			}
			for(int i=1;i<=cnt;i++)qz[i]=0;
		}
	}
	solve(-1e9,1e9,all);
	for(int i=1;i<=q;i++)if(op[i]==2){
		if(ans[i]<-1e17) puts("Impossible");
		else printf("%lld\n",ans[i]);
	}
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