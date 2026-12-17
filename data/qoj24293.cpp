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

int n,q,a[500005],x[500005],y[500005];
ll b[500005],tim[500005];

int L[500005],R[500005];
ll now[500005];
bool dir[500005],ok[500005];

ll v[1000005],cnt;
int idx[1000005],idy[1000005];
int prv[1000005],nxt[1000005];
ll qz[1000005];

bool mk[1000005];

int findpos(ll x){
	return lower_bound(v+1,v+cnt+1,x)-v;
}
int findpos2(ll x){
	return upper_bound(v+1,v+cnt+1,x)-(v+1);
}
void procedure(int cid){
	// cout<<"#cid="<<cid<<endl;
	n=read(),q=read();
	cnt=0;
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++)x[i]=read(),v[++cnt]=x[i];

	for(int i=1;i<=q;i++){
		b[i]=read(),y[i]=read(),tim[i]=read();
		v[++cnt]=y[i],ok[i]=0;
	}

	// if(cid==99153){
		// cerr<<n<<" "<<q<<endl;
		// int c=-129758001;
		// for(int i=1;i<=n;i++)cerr<<a[i]<<" "; cerr<<endl;
		// for(int i=1;i<=n;i++)cerr<<x[i]+c<<" "; cerr<<endl;
		// for(int i=1;i<=q;i++)cerr<<b[i]<<" "<<y[i]+c<<" "<<tim[i]<<endl;
	// }
	sort(v+1,v+cnt+1);
	cnt=unique(v+1,v+cnt+1)-(v+1);

	for(int i=1;i<=cnt;i++)idx[i]=idy[i]=0;

	for(int i=1;i<=n;i++){
		x[i]=findpos(x[i]);
		idx[x[i]]=i;
	}
	for(int i=1;i<=cnt;i++){
		qz[i]=qz[i-1];
		if(idx[i]) qz[i]+=a[idx[i]];
	}
	for(int i=1;i<=q;i++){
		y[i]=findpos(y[i]);
		L[i]=R[i]=y[i],dir[i]=1,now[i]=0;
		idy[y[i]]=i;
	}

	for(int B=0;B<=30;B++){
		int vL=(1<<B);
		for(int i=1;i<=cnt;i++)mk[i]=(idx[i] && a[idx[i]]>=vL);

		// cout<<"solving B="<<B<<endl;
		prv[0]=0;
		for(int i=1;i<=cnt;i++)
			prv[i]=mk[i]?i:prv[i-1];

		nxt[cnt+1]=cnt+1;
		for(int i=cnt;i>=1;i--)
			nxt[i]=mk[i]?i:nxt[i+1];

		for(int i=1;i<=q;i++){
			int l=prv[y[i]],r=nxt[y[i]];

			// cout<<"query "<<i<<" at "<<L[i]<<"->"<<R[i]<<endl;
			// cout<<"find l="<<l<<" r="<<r<<endl;
			// cout<<"covering "<<L[i]<<" "<<R[i]<<" dir="<<dir[i]<<" tim="<<tim[i]<<endl;

			if(ok[i])continue;
			if(dir[i]){
				if(R[i]==r)continue;
				if(r==cnt+1||tim[i]<v[r]-v[R[i]]){
					ll pos=v[R[i]]+tim[i];
					b[i]+=qz[findpos2(pos)]-qz[R[i]];
					ok[i]=1;continue;
				}
				tim[i]-=v[r]-v[R[i]];
				b[i]+=qz[r-1]-qz[R[i]];
				// assert(r>R[i]);
				if(b[i]>=a[idx[r]]){
					b[i]+=a[idx[r]];
					R[i]=r;
				}else{
					R[i]=r-1,dir[i]=0;
					if(l==0||tim[i]<v[r]-v[l]){
						ll pos=v[r]-tim[i];
						b[i]+=max(0ll,qz[L[i]-1]-qz[findpos(pos)-1]);
						ok[i]=1;continue;
					}
					tim[i]-=v[r]-v[l];
					b[i]+=qz[L[i]-1]-qz[l];
					// assert(L[i]>l);
					if(b[i]>=a[idx[l]]){
						b[i]+=a[idx[l]];
						L[i]=l;
					}else{
						L[i]=l+1;
						if(tim[i]<v[r]-v[l]||b[i]<a[idx[r]]){
							ok[i]=1;
						}else{
							tim[i]-=v[r]-v[l],b[i]+=a[idx[r]];
							R[i]=r;
							dir[i]=1;
						}
					}
				}
			}else{
				if(L[i]==l)continue;
				if(l==0||tim[i]<v[L[i]]-v[l]){
					// assert(tim[i]>=0);
					ll pos=v[L[i]]-tim[i];
					b[i]+=qz[L[i]-1]-qz[findpos(pos)-1];
					// assert(L[i]>=findpos(pos));
					ok[i]=1;continue;
				}
				tim[i]-=v[L[i]]-v[l];
				b[i]+=qz[L[i]-1]-qz[l];
				if(b[i]>=a[idx[l]]){
					b[i]+=a[idx[l]];
					L[i]=l;
				}else{
					L[i]=l+1,dir[i]=1;
					if(r==cnt+1||tim[i]<v[r]-v[l]){
						ll pos=v[l]+tim[i];
						b[i]+=max(0ll,qz[findpos2(pos)]-qz[R[i]]);
						ok[i]=1;continue;
					}
					tim[i]-=v[r]-v[l];
					b[i]+=qz[r-1]-qz[R[i]];
					// assert(r>R[i]);
					if(b[i]>=a[idx[r]]){
						b[i]+=a[idx[r]];
						R[i]=r;
					}else{
						R[i]=r-1;
						if(tim[i]<v[r]-v[l]||b[i]<a[idx[l]]){
							ok[i]=1;
						}else{
							tim[i]-=v[r]-v[l],b[i]+=a[idx[l]];
							L[i]=l;
							dir[i]=0;
						}
					}
				}
			}
		}
	}
	for(int i=1;i<=q;i++)
		printf("%lld ",b[i]);
	puts("");
}
int main(){
	ll c=read(),T=read();
	for(int i=1;i<=T;i++)procedure(i);
}