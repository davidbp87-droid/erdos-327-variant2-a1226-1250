// Exact MIS decision alpha(G_n)>=K, G_n: x~y iff (x+y)|2xy (Erdos 327 variant 2)
// Branch-and-reduce: deg0/1, deg2 folding, deg2-triangle, clique-neighborhood,
// domination; component split; clique-cover bound.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXV 8000
static int*adjl[MAXV]; static int adjn[MAXV]; static int adjcap[MAXV];
static int curN; static long long nodes=0, folds=0;
static int mark[MAXV]; static int marktok=1;
typedef struct { unsigned char alive[MAXV]; int list[MAXV]; int cnt; } State;
static void add_adj(int u,int v){
  if(adjn[u]==adjcap[u]){adjcap[u]=adjcap[u]?adjcap[u]*2:8;adjl[u]=realloc(adjl[u],adjcap[u]*sizeof(int));}
  adjl[u][adjn[u]++]=v;
}
static int is_adj(int u,int v){for(int i=0;i<adjn[u];i++)if(adjl[u][i]==v)return 1;return 0;}
static void rebuild(State*s){s->cnt=0;for(int v=0;v<curN;v++)if(s->alive[v])s->list[s->cnt++]=v;}
static int clique_cover_bound(State*s){
  static unsigned char covered[MAXV];
  for(int i=0;i<s->cnt;i++)covered[s->list[i]]=0;
  int cnt=0;
  for(int ii=0;ii<s->cnt;ii++){int v=s->list[ii]; if(covered[v])continue; cnt++;
    int clique[256]; int ck=0; clique[ck++]=v; covered[v]=1;
    for(int jj=0;jj<adjn[v];jj++){int u=adjl[v][jj]; if(!s->alive[u]||covered[u])continue;
      int ok=1; for(int t=0;t<ck;t++) if(!is_adj(u,clique[t])){ok=0;break;}
      if(ok&&ck<256){clique[ck++]=u;covered[u]=1;}
    }
  }
  return cnt;
}
static int solve_state(State*s,int need);
static int solve_comps(State*comps,int*bounds,int ncomp,int idx,int need){
  if(need<=0)return 1; if(idx>=ncomp)return 0;
  int suffix=0;for(int i=idx;i<ncomp;i++)suffix+=bounds[i];
  if(suffix<need)return 0;
  if(idx==ncomp-1)return solve_state(&comps[idx],need);
  int rest=0;for(int i=idx+1;i<ncomp;i++)rest+=bounds[i];
  int lo=need-rest; if(lo<0)lo=0; int hi=bounds[idx]; if(hi>need)hi=need;
  for(int k=hi;k>=lo;k--)
    if(solve_state(&comps[idx],k)&&solve_comps(comps,bounds,ncomp,idx+1,need-k))return 1;
  return 0;
}
// fold record for undo
typedef struct{int u;int nb[2048];int nk;} Fold;
static int solve_state(State*in,int need){
  State s=*in; int taken=0; int changed=1;
  Fold*myfolds=malloc(sizeof(Fold)*2048); int nf=0;
  int result=-1;
  while(changed){
    changed=0;
    if(taken>=need){result=1;goto done;}
    rebuild(&s); if(s.cnt==0){result=(taken>=need);goto done;}
    for(int ii=0;ii<s.cnt;ii++){int v=s.list[ii]; if(!s.alive[v])continue;
      int nb[2048],k=0; for(int j=0;j<adjn[v]&&k<2048;j++){int u=adjl[v][j]; if(s.alive[u])nb[k++]=u;}
      if(k==0){taken++;s.alive[v]=0;changed=1;continue;}
      if(k==1){taken++;s.alive[v]=0;s.alive[nb[0]]=0;changed=1;continue;}
      if(k==2){
        int a=nb[0],b=nb[1];
        if(is_adj(a,b)){taken++;s.alive[v]=0;s.alive[a]=0;s.alive[b]=0;changed=1;continue;}
        // fold v,a,b -> u adjacent to (N(a) U N(b)) \ {v,a,b}; alpha += 1
        if(nf<2048&&curN<MAXV-2){
          marktok++;
          int un[2048],uk=0;
          for(int t=0;t<2;t++){int w0=t?a:b;
            for(int j=0;j<adjn[w0];j++){int w=adjl[w0][j];
              if(!s.alive[w]||w==v||w==a||w==b)continue;
              if(mark[w]==marktok)continue; mark[w]=marktok;
              if(uk<2048)un[uk++]=w;
            }}
          int u=curN++; adjn[u]=0;
          myfolds[nf].u=u; myfolds[nf].nk=uk;
          for(int j=0;j<uk;j++){myfolds[nf].nb[j]=un[j];add_adj(u,un[j]);add_adj(un[j],u);}
          nf++; folds++;
          s.alive[v]=0;s.alive[a]=0;s.alive[b]=0;s.alive[u]=1;taken++;changed=1;continue;
        }
      }
      if(k<=12){
        int clique=1;
        for(int i=0;i<k&&clique;i++)for(int j=i+1;j<k;j++)if(!is_adj(nb[i],nb[j])){clique=0;break;}
        if(clique){taken++;s.alive[v]=0;for(int i=0;i<k;i++)s.alive[nb[i]]=0;changed=1;continue;}
      }
    }
    if(changed)continue;
    rebuild(&s);
    for(int ii=0;ii<s.cnt&&!changed;ii++){int v=s.list[ii];
      for(int j=0;j<adjn[v];j++){int u=adjl[v][j]; if(!s.alive[u])continue;
        int sub=1;
        for(int t=0;t<adjn[u];t++){int w=adjl[u][t]; if(!s.alive[w])continue;
          if(w!=v&&!is_adj(w,v)){sub=0;break;}}
        if(sub){s.alive[v]=0;changed=1;break;}
      }
    }
  }
  if(taken>=need){result=1;goto done;}
  rebuild(&s); if(s.cnt==0){result=0;goto done;}
  if(taken+s.cnt<need){result=0;goto done;}
  if(taken+clique_cover_bound(&s)<need){result=0;goto done;}
  {
    static unsigned char seen[MAXV];
    for(int i=0;i<s.cnt;i++)seen[s.list[i]]=0;
    State*comps=malloc(sizeof(State)*128); int bounds[128]; int ncomp=0;
    for(int ii=0;ii<s.cnt;ii++){int v=s.list[ii]; if(seen[v])continue;
      State c; memset(c.alive,0,sizeof c.alive);
      int stack[MAXV],sp=0; stack[sp++]=v; seen[v]=1;
      while(sp){int u=stack[--sp]; c.alive[u]=1;
        for(int j=0;j<adjn[u];j++){int w=adjl[u][j]; if(s.alive[w]&&!seen[w]){seen[w]=1;stack[sp++]=w;}}}
      rebuild(&c);
      if(ncomp<128){comps[ncomp]=c;bounds[ncomp]=clique_cover_bound(&c);ncomp++;}
      else {ncomp=999;break;}
    }
    if(ncomp>1&&ncomp<=128){
      for(int i=0;i<ncomp;i++)for(int j=i+1;j<ncomp;j++)if(bounds[j]>bounds[i]){
        int tb=bounds[i];bounds[i]=bounds[j];bounds[j]=tb;State tc=comps[i];comps[i]=comps[j];comps[j]=tc;}
      result=solve_comps(comps,bounds,ncomp,0,need-taken);
      free(comps); goto done;
    }
    free(comps);
  }
  nodes++;
  int bv=-1,bd=-1;
  for(int ii=0;ii<s.cnt;ii++){int v=s.list[ii];int d=0;
    for(int j=0;j<adjn[v];j++)if(s.alive[adjl[v][j]])d++;
    if(d>bd){bd=d;bv=v;}}
  {State b=s; b.alive[bv]=0; for(int j=0;j<adjn[bv];j++)b.alive[adjl[bv][j]]=0;
   if(solve_state(&b,need-taken-1)){result=1;goto done;}}
  {State b=s; b.alive[bv]=0;
   result=solve_state(&b,need-taken);goto done;}
done:
  // undo folds in reverse
  for(int i=nf-1;i>=0;i--){
    int u=myfolds[i].u;
    for(int j=0;j<myfolds[i].nk;j++){int w=myfolds[i].nb[j];
      // remove u from adjl[w] (should be present; swap-with-last)
      for(int t=adjn[w]-1;t>=0;t--)if(adjl[w][t]==u){adjl[w][t]=adjl[w][--adjn[w]];break;}
    }
    adjn[u]=0;
  }
  if(nf>0)curN=myfolds[0].u;
  free(myfolds);
  return result;
}
int main(int argc,char**argv){
  int n=atoi(argv[1]);int K=atoi(argv[2]);curN=n;
  for(int x=1;x<=n;x++)for(int y=x+1;y<=n;y++)if((2LL*x*y)%(x+y)==0){
    add_adj(x-1,y-1);add_adj(y-1,x-1);
  }
  State s; memset(s.alive,0,sizeof s.alive); for(int i=0;i<n;i++)s.alive[i]=1; rebuild(&s);
  int r=solve_state(&s,K);
  printf("n=%d K=%d alpha>=K:%d nodes=%lld folds=%lld\n",n,K,r,nodes,folds);
  return 0;
}
