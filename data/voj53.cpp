// created time: 2026-12-01 07:28:39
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

int reduce(int x){ return x>=mod?x-mod:x; }
inline ll qpow(ll a,ll b){
	ll ans=1, base=a;
	while(b){
		if(b&1) ans=ans*base%mod;
		base=base*base%mod; b>>=1;
	}
	return ans;
}
inline ll INV(ll x){ return qpow(x, mod-2); }
int n,k;
struct Node{
	ll x,L,R,w;
	Node(ll X=0){x=X;}
}a[100005];
ll sum[100005];
bool operator< (const Node &A,const Node &B){ return A.x<B.x; }
struct ST{
	int f[20][200005],o;
	int get(int x,int y){ return o?min(x,y):max(x,y); }
	void init(){
		for(int i=1;(1<<i)<=n;i++)
			for(int j=1;j<=n-(1<<i)+1;j++)f[i][j]=get(f[i-1][j],f[i-1][j+(1<<i-1)]);
	}
	int query(int l,int r){
		int p=lg2(r-l+1);
		return get(f[p][l],f[p][r-(1<<p)+1]);
	}
}sl,sr;
int el[200005],er[200005];
struct Info{
	ll v; int c;
	Info(){ v=-1e18,c=0; }
	Info(ll V,int C){ v=V,c=C; }
}f[100005],g[100005];
inline Info operator+(const Info &A,const Info &B){
	if(A.v!=B.v) return A.v>B.v?A:B;
	else return Info(A.v,reduce(A.c+B.c));
} 
inline Info& operator+=(Info &A,const Info &B){ return A=A+B; }
struct sgt{
	int m;
	Info t[400005];
	void init(){
		m=1;
		while(m<=n+2)m<<=1;
		for(int i=1;i<2*m;i++)t[i]=Info();
	}
	inline void pushup(int x){ t[x]=t[x<<1]+t[x<<1|1]; }
	void upd(int x,const Info &v){
		for(t[x+=m]=v;x>1;)pushup(x>>=1);
	}
	Info qry(int l,int r){
		Info ret;
		for(l+=m-1,r+=m+1;l+1<r;l>>=1,r>>=1){
			if(~l&1) ret+=t[l^1];
			if(r&1) ret+=t[r^1];
		}
		return ret;
	}
}T;
vector<int>del[100005];
void procedure(){
	n=read(),k=read();
	for(int i=1;i<=n;i++)
		a[i].x=read(),a[i].L=a[i].x-read(),a[i].R=a[i].x+read(),a[i].w=read();
	sort(a+1,a+n+1);
	sl.o=1;
	for(int i=1;i<=n;i++){
		a[i].L=lower_bound(a+1,a+n+1,Node(a[i].L))-a;
		a[i].R=upper_bound(a+1,a+n+1,Node(a[i].R))-(a+1);
		sl.f[0][i]=a[i].L,sr.f[0][i]=a[i].R;
	}
	sl.init(),sr.init();
	for(int i=1;i<=n;i++){
		sum[i]=sum[i-1]+a[i].w;
	}
	for(int i=1;i<=n;i++){
		int l=i,r=n; el[i]=i-1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(sl.query(i,mid)>=i)el[i]=mid,l=mid+1;
			else r=mid-1;
		}
		l=1,r=i; er[i]=i+1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(sr.query(mid,i)<=i)er[i]=mid,r=mid-1;
			else l=mid+1;
		}
	}
	for(int i=0;i<n;i++)del[el[i+1]+1].pb(i);
	for(int t=0;t<k;t++){
		T.init();
		Info cur=t?Info():Info(0,1);
		for(int i=0;i<n;i++){
			g[i]=cur,g[i].v-=sum[i];
			cur+=f[i];
		}
		for(int i=1;i<=n;i++){
			T.upd(i,g[i-1]);
			for(int x:del[i])T.upd(x+1,Info());
			f[i]=T.qry(er[i],i),f[i].v+=sum[i];
		}
	}
	Info ans;
	for(int i=1;i<=n;i++)ans+=f[i];
	if(ans.v<-1e17)puts("Impossible");
	else printf("%lld %d\n",ans.v,ans.c);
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