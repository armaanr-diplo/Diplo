#include <bits/stdc++.h>
using namespace std;
// reads board, plays bot games. No convoys; full move/support/hold/retreat/build adjudication.
typedef vector<vector<int>> G; int N,P=8,CAP; vector<int> sc,home,type_; G adj[2]; vector<vector<char>> can[2]; vector<string> code;
struct U{int p,o,t;}; vector<U> start;
mt19937_64 rg; double CW=8,AG=1; int FL=0,AL=0,SA=0,SB=0,SY=0; vector<int> team; inline int rn(int n){return rg()%n;}
struct O{char k;int to,from;int via=-1,via2=-1; O(char k='H',int to=0,int from=0):k(k),to(to),from(from){}}; int CV=0,CS=0,BQ=-1; double BS=0;  // H, M to, S from->to (from==to: support hold)
struct Adj{
 vector<U>&u; vector<O>&o; int n; vector<int> at; vector<char> st,res; vector<int> dep;
 Adj(vector<U>&u,vector<O>&o):u(u),o(o),n(u.size()),at(N,-1),st(n,0),res(n,0){for(int i=0;i<n;i++)at[u[i].p]=i;}
 int sup(int i,int ex){int c=0;for(int j=0;j<n;j++)if(o[j].k=='S'&&o[j].from==u[i].p&&u[j].o!=ex){ if(o[i].k=='M'? (o[j].to==o[i].to&&o[j].from!=o[j].to):(o[j].to==o[j].from)) c+=resolve(j);} return c;}
 bool h2h(int i){if(o[i].via>=0)return 0; int d=at[o[i].to];return d>=0&&o[d].k=='M'&&o[d].to==u[i].p&&o[d].via<0;}
 bool path(int i){ for(int f:{o[i].via,o[i].via2})if(f>=0)for(int j=0;j<n;j++)if(o[j].k=='M'&&o[j].to==u[f].p&&u[j].o!=u[f].o&&resolve(j))return 0; return 1;}
 int attack(int i){int d=at[o[i].to]; if(d<0)return 1+sup(i,-1); if(o[d].k=='M'&&!h2h(i)&&resolve(d))return 1+sup(i,-1); if(u[d].o==u[i].o)return 0; return 1+sup(i,u[d].o);}
 int hold(int p){int d=at[p]; if(d<0)return 0; if(o[d].k=='M')return resolve(d)?0:1; return 1+sup(d,-1);}
 int prevent(int j){ if(o[j].via>=0&&!path(j))return 0; if(h2h(j)&&resolve(at[o[j].to]))return 0; return 1+sup(j,-1);}
 bool adjud(int i){
  if(o[i].k=='M'){if(o[i].via>=0&&!path(i))return 0; int a=attack(i); if(a==0)return 0; int r=h2h(i)?1+sup(at[o[i].to],-1):hold(o[i].to); if(a<=r)return 0;
   for(int j=0;j<n;j++)if(j!=i&&o[j].k=='M'&&o[j].to==o[i].to&&a<=prevent(j))return 0; return 1;}
  if(o[i].k=='S'){for(int j=0;j<n;j++)if(o[j].k=='M'&&o[j].to==u[i].p&&u[j].o!=u[i].o){ if(o[j].via>=0&&!path(j))continue; if(u[j].p!=o[i].to)return 0; if(resolve(j))return 0;} return 1;}
  return 1;}
 bool resolve(int i){ if(st[i]==2)return res[i]; if(st[i]==1){ if(find(dep.begin(),dep.end(),i)==dep.end())dep.push_back(i); return res[i];}
  size_t od=dep.size(); res[i]=0;st[i]=1; bool a=adjud(i); if(dep.size()==od){ if(st[i]!=2){res[i]=a;st[i]=2;} return a;}
  if(dep[od]!=i){dep.push_back(i);res[i]=a;return a;}
  while(dep.size()>od){st[dep.back()]=0;dep.pop_back();}
  res[i]=1;st[i]=1; bool b=adjud(i); if(a==b){while(dep.size()>od){st[dep.back()]=0;dep.pop_back();} res[i]=a;st[i]=2;return a;}
  // backup: all moves -> circular success; otherwise paradox -> supports fail
  vector<int> c(dep.begin()+od,dep.end()); dep.resize(od); bool allm=1; for(int x:c)if(o[x].k!='M')allm=0;
  for(int x:c)st[x]=0; for(int x:c){ if(allm){res[x]=1;st[x]=2;} else if(o[x].k=='S'){res[x]=0;st[x]=2;} } if(!allm&&o[i].k=='M'){} return resolve(i);}
};
const int D=8; double Wsp[D]={300,1000,60,20,10,6,4,2},Wfa[D]={1000,200,50,20,10,6,4,2};
struct Bot{ // values per (node type, province)
 vector<double> val[2]; vector<int> strg,comp;
 void run(int me,const vector<U>&u,const vector<int>&own,bool fall,double aw,double dw){
  vector<double> size(P+1); vector<int> ns(P+1,0); for(int i=0;i<N;i++)if(sc[i]&&own[i]>=0)ns[own[i]]++; for(int q=0;q<P;q++)size[q]=FL?45:ns[q]*ns[q]+4*ns[q]+16;
  vector<double> base(N,0); strg.assign(N,0); vector<vector<int>> cn(P,vector<int>(N,0));
  for(auto&x:u)for(int q:adj[x.t][x.p])cn[x.o][q]++; for(auto&x:u)cn[x.o][x.p]++;
  comp.assign(N,0); for(int i=0;i<N;i++){strg[i]=cn[me][i];for(int q=0;q<P;q++)if(team[q]!=team[me])comp[i]=max(comp[i],cn[q][i]);}
  for(int i=0;i<N;i++)if(sc[i]){ if(own[i]==me){double m=0;for(int q=0;q<P;q++)if(team[q]!=team[me]&&cn[q][i])m=max(m,size[q]);base[i]=dw*m;} else if(own[i]>=0&&team[own[i]]==team[me])base[i]=0; else base[i]=aw*AG*(own[i]<0?45:size[own[i]]);}
  double*W=fall?Wfa:Wsp;
  for(int t=0;t<2;t++){vector<double> pr(N,0),nx(N); for(int i=0;i<N;i++)if(type_[i]!=(t?0:2))pr[i]=base[i]; val[t].assign(N,0);
   for(int d=0;d<D;d++){for(int i=0;i<N;i++)val[t][i]+=W[d]*pr[i]; for(int i=0;i<N;i++){double s=pr[i];for(int j:adj[t][i])s+=pr[j];nx[i]=s/5;} pr=nx;}
   for(int i=0;i<N;i++)val[t][i]+=1500.*strg[i]*8-1500.*comp[i]*CW;}
 }
 vector<O> orders(int me,const vector<U>&u,const vector<int>&own,const vector<O>&prev,const vector<char>&set_){
  vector<O> o(u.size(),O('H',0,0)); vector<int> mine; for(size_t i=0;i<u.size();i++)if(u[i].o==me)mine.push_back(i); shuffle(mine.begin(),mine.end(),rg);
  vector<int> at(N,-1);for(int i:mine)at[u[i].p]=i; vector<char> done(u.size(),0),block(N,0); vector<int> target(N,-1); for(size_t i=0;i<u.size();i++)if(u[i].o!=me&&team[u[i].o]==team[me]){ if(set_[i]&&prev[i].k=='M')target[prev[i].to]=i; else {block[u[i].p]=1; if(set_[i])target[u[i].p]=i;} } for(int i=0;i<N;i++)if(sc[i]&&own[i]>=0&&own[i]!=me&&team[own[i]]==team[me])block[i]=1; deque<int> q(mine.begin(),mine.end()); int guard=0;
  vector<char> cs(u.size(),0); struct CC{double v;int second;int f,f2;};
  while(!q.empty()&&guard++<400){int i=q.front();q.pop_front(); if(done[i])continue; vector<CC> c; c.push_back({val[u[i].t][u[i].p],u[i].p,-1,-1}); for(int d:adj[u[i].t][u[i].p])if(!cs[i]||0||1)c.push_back({val[u[i].t][d],d,-1,-1});
   if(CV&&u[i].t==0&&type_[u[i].p]==1){ auto okf=[&](int f){return f>=0&&u[f].t==1&&u[f].o==me&&type_[u[f].p]==2&&(!done[f]||(CS&&(o[f].k=='S'||o[f].k=='H'||o[f].k=='C')));}; auto cost=[&](int f){ if(done[f])return 0.; double b=val[1][u[f].p],z=b; for(int d:adj[1][u[f].p])b=max(b,val[1][d]); return (b-z)*(CS?.3:.5);};
     for(int s1:adj[1][u[i].p])if(type_[s1]==2){int f=at[s1]; if(!okf(f))continue; double c1=cost(f); for(int d:adj[1][s1]){ if(type_[d]==1){ if(d!=u[i].p&&!can[0][u[i].p][d])c.push_back({val[0][d]*.97-c1,d,f,-1}); } else if(type_[d]==2){int f2=at[d]; if(f2==f||!okf(f2))continue; double c2=cost(f2); for(int e:adj[1][d])if(type_[e]==1&&e!=u[i].p&&!can[0][u[i].p][e]&&!can[1][e][s1])c.push_back({val[0][e]*.95-c1-c2,e,f,f2});} } } }
   sort(c.begin(),c.end(),[](const CC&a,const CC&b){return a.v>b.v;});
   size_t k=0; while(k+1<c.size()){double cur=c[k].v,nx=c[k+1].v; if(rn(100)<50&&rn(100)>=(cur-nx)*500/max(1.,fabs(cur)))k++; else break;}
   for(size_t z=0;z<c.size();z++){ auto&cc=c[(k+z)%c.size()]; int d=cc.second; if(cc.f>=0&&((done[cc.f]&&!CS)||(cc.f2>=0&&done[cc.f2]&&!CS)))continue;
    if(d==u[i].p){o[i]=O('H',0,0);done[i]=1;target[d]=i;break;}
    int a=at[d]; if(cc.f>=0&&target[d]>=0)continue; if(a<0&&target[d]>=0&&u[target[d]].o!=me){int b=target[d]; if(comp[d]>0){ if(prev[b].k=='M')o[i]=O('S',d,u[b].p); else o[i]=O('S',d,d); done[i]=1;break;} continue;} if(block[d])continue;
    if(a>=0&&!done[a]&&guard<300){ // let the occupant decide first
      q.push_front(i);q.erase(find(q.begin(),q.end(),a));q.push_front(a);break;}
    if(a>=0&&!done[a])continue;
    if(a>=0&&o[a].k!='M'){ if(comp[d]>0&&can[u[i].t][u[i].p][d]&&cc.f<0){o[i]=O('S',d,d);done[i]=1;break;} continue;}
    if(target[d]>=0){int b=target[d]; if(comp[d]>0){o[i]=O('S',d,u[b].p);done[i]=1;break;} continue;}
    if(cs[i])continue; o[i]=O('M',d,0);target[d]=i;done[i]=1; if(cc.f>=0){o[i].via=cc.f;o[i].via2=cc.f2; for(int f:{cc.f,cc.f2})if(f>=0){ if(CS)cs[f]=1; else {o[f]=O('C',0,0);done[f]=1;} target[u[f].p]=f; }} break;}
   if(!done[i]&&(q.empty()||q.front()==i)){o[i]=O('H',0,0);done[i]=1;}
  }
  return o;}
};
int main(int c,char**v){ int games=atoi(v[1]),years=atoi(v[2]); rg.seed(c>3?atoi(v[3]):1); if(getenv("FL"))FL=1; if(getenv("CV"))CV=1; if(getenv("CS"))CV=CS=1; if(getenv("BQ")){BQ=atoi(getenv("BQ"));BS=atof(getenv("BS"));} if(getenv("AL"))AL=atoi(getenv("AL")); if(const char*e=getenv("STAB")){SA=e[0]-48;SB=e[1]-48;SY=atoi(e+2);} if(getenv("CW"))CW=atof(getenv("CW")); if(getenv("AG"))AG=atof(getenv("AG")); cin>>N>>CAP; sc.resize(N);home.resize(N);type_.resize(N);code.resize(N); for(int i=0;i<N;i++)cin>>code[i]>>type_[i]>>sc[i]>>home[i]; // type 0 inland 1 coast 2 sea
 for(int t=0;t<2;t++){adj[t].assign(N,{});can[t].assign(N,vector<char>(N,0));int m;cin>>m;while(m--){int a,b;cin>>a>>b;adj[t][a].push_back(b);adj[t][b].push_back(a);can[t][a][b]=can[t][b][a]=1;}}
 int m;cin>>m;while(m--){U x;cin>>x.p>>x.o>>x.t;start.push_back(x);} 
 vector<double> solo(P),surv(P),fin(P),y1(P),y3(P),y6(P),top(P),share(P); int draws=0; vector<vector<double>> first(N,vector<double>(P,0)); double len=0;
 vector<double> conf(N,0); double oc[2][5]={{0}},cvn=0,cvok=0,fs[11]={0},ts[11]={0}; vector<double> pf(P,0),pt(P,0); const int YM=6; vector<vector<vector<double>>> fo(YM+1,vector<vector<double>>(P,vector<double>(P,0))),fc=fo; vector<double> dis1(YM+1,0); vector<vector<double>> dq(YM+1,vector<double>(P,0)),none_(YM+1,vector<double>(P,0)); vector<double> tops(P,0),topn(P,0);
 for(int g=0;g<games;g++){auto u=start; vector<vector<int>> cl(P,vector<int>(P,0)),cum(P,vector<int>(P,0)); vector<int> own(N,-1); for(int i=0;i<N;i++)if(home[i]>=0)own[i]=home[i]; bool over=0; int y;
  for(y=1;y<=years&&!over;y++){ if((y-1)%2==0||(SY&&y==SY+1)){ team.resize(P);iota(team.begin(),team.end(),0); static vector<char> fx; if(fx.empty()){fx.assign(P,0);} if(const char*e=getenv("FIXT")){int g=-1;for(const char*c=e;*c;c++){if(*c=='-'){g=-1;continue;} int q=*c-'0'; if(g<0)g=q; team[q]=g; fx[q]=1;}} if(SY&&y>SY){team[SA]=SA;team[SB]=SB;} if(AL){vector<int> l; vector<int> cn(P,0);for(int i=0;i<N;i++)if(sc[i]&&own[i]>=0)cn[own[i]]++; for(int q=0;q<P;q++)if(cn[q]&&!fx[q])l.push_back(q); shuffle(l.begin(),l.end(),rg); size_t i=0; while(i<l.size()){int k=AL==1?2:AL==2?1+rn(3):AL; for(int j=0;j<k&&i<l.size();j++,i++)team[l[i]]=l[i-j];}} }
   for(int s=0;s<2;s++){ vector<O> o(u.size(),O('H',0,0)); vector<char> set_(u.size(),0); vector<int> ord(P);iota(ord.begin(),ord.end(),0);shuffle(ord.begin(),ord.end(),rg); for(int me:ord){auto keep=team; if(SY&&y==SY&&me==SA){team[SA]=90;team[SB]=91;} Bot b;b.run(me,u,own,s,s?600:700,s?400:300);auto r=b.orders(me,u,own,o,set_); team=keep;for(size_t i=0;i<u.size();i++)if(u[i].o==me){o[i]=r[i];set_[i]=1;}}
    Adj A(u,o); int n=u.size(); vector<int> r(n); for(int i=0;i<n;i++)r[i]=A.resolve(i);
    for(int i=0;i<n;i++){oc[u[i].t][o[i].k=='M'?0:o[i].k=='S'?1:o[i].k=='C'?2:3]++; if(o[i].via>=0){cvn++;cvok+=r[i];}} if(y<=YM){ vector<vector<char>> hit(P,vector<char>(P,0)); auto mk=[&](int a,int b){if(a!=b&&b>=0){hit[a][b]=hit[b][a]=1;}};
     for(int i=0;i<n;i++){ int d=-1; if(o[i].k=='M')d=o[i].to; else if(o[i].k=='S'&&o[i].from!=o[i].to)d=o[i].to; if(d<0)continue; int q=A.at[d]; if(q>=0&&u[q].o!=u[i].o&&!(o[q].k=='M'&&r[q]&&!(o[q].to==u[i].p)))mk(u[i].o,u[q].o); if(sc[d]&&own[d]>=0&&own[d]!=u[i].o)mk(u[i].o,own[d]); if(o[i].k=='M')for(int j=0;j<i;j++)if(o[j].k=='M'&&o[j].to==d)mk(u[i].o,u[j].o);}
     for(int a=0;a<P;a++)for(int b=0;b<P;b++)if(hit[a][b]){cl[a][b]++;cum[a][b]|=(1<<y);} }
    vector<int> occ(N,-1),from(N,-1); vector<char> dis(n,0),stand(N,0); vector<U> nu; 
    for(int i=0;i<n;i++)if(o[i].k=='M'&&r[i]){occ[o[i].to]=i;from[o[i].to]=u[i].p;} else if(o[i].k=='M')stand[o[i].to]=1;
    vector<pair<int,int>> ret;
    for(int i=0;i<n;i++){ if(o[i].k=='M'&&r[i]){nu.push_back({o[i].to,u[i].o,u[i].t});continue;} if(occ[u[i].p]>=0&&occ[u[i].p]!=i){dis[i]=1;continue;} occ[u[i].p]=i;nu.push_back(u[i]);}
    map<int,vector<int>> rt; for(int i=0;i<n;i++)if(dis[i]){Bot b;b.run(u[i].o,nu,own,!s,650,350);int best=-1;for(int d:adj[u[i].t][u[i].p])if(occ[d]<0&&!stand[d]&&d!=from[u[i].p]&&(best<0||b.val[u[i].t][d]>b.val[u[i].t][best]))best=d; if(best>=0)rt[best].push_back(i);}
    for(auto&k:rt)if(k.second.size()==1){int i=k.second[0];nu.push_back({k.first,u[i].o,u[i].t});}
    u=nu;}
   if(y<=YM)for(int a=0;a<P;a++){int k=0,kc=0;for(int b=0;b<P;b++){if(cum[a][b]>>y&1){k++;fo[y][a][b]++;} if(cum[a][b]){kc++;fc[y][a][b]++;}} dq[y][a]+=k; none_[y][a]+=kc;}
   if(y==5)for(int a=0;a<P;a++){int t=0,m=0;for(int b=0;b<P;b++){t+=cl[a][b];m=max(m,cl[a][b]);} if(t>=3){tops[a]+=double(m)/t;topn[a]++;}}
   for(auto&x:u)if(sc[x.p]){ if(y==1&&home[x.p]<0)first[x.p][x.o]++; own[x.p]=x.o;}
   for(auto&x:u){ts[min(y,10)]++;fs[min(y,10)]+=x.t; if(y>=2&&y<=7){pt[x.o]++;pf[x.o]+=x.t;}} vector<int> ns(P,0),nn(P,0);for(int i=0;i<N;i++)if(sc[i]&&own[i]>=0)ns[own[i]]++; for(auto&x:u)nn[x.o]++;
   for(int q=0;q<P;q++){ if(y==1)y1[q]+=ns[q]; if(y==3)y3[q]+=ns[q]; if(y==6)y6[q]+=ns[q];}
   for(int q=0;q<P;q++)if(ns[q]>=CAP){solo[q]++;over=1;}
   if(over||y==years){int mx=*max_element(ns.begin(),ns.end()),k=count(ns.begin(),ns.end(),mx); double sq=0;for(int x:ns)sq+=x*x; for(int q=0;q<P;q++){fin[q]+=ns[q];surv[q]+=ns[q]>0;if(ns[q]==mx)top[q]+=1./k;share[q]+=ns[q]*ns[q]/sq;} len+=y; break;}
   for(int q=0;q<P;q++){ while(nn[q]<ns[q]){ Bot b;b.run(q,u,own,0,700,300); vector<char> oc(N,0);for(auto&x:u)oc[x.p]=1; double bv=-1e18;int bp=-1,bt=0; double fl=0,tt=0;for(auto&x:u)if(x.o==q){tt++;fl+=x.t;}
      for(int i=0;i<N;i++)if(home[i]==q&&own[i]==q&&!oc[i])for(int t=0;t<2;t++){if(t&&type_[i]!=1)continue; double w=b.val[t][i]*(1+rn(40)/100.)*(t? (fl/max(1.,tt)>.5?.5:1.):1.); if(q==BQ&&(t==1)!=(fl/max(1.,tt)<BS))w-=1e12; if(w>bv){bv=w;bp=i;bt=t;}}
      if(bp<0)break; u.push_back({bp,q,bt});nn[q]++;}
     while(nn[q]>ns[q]){Bot b;b.run(q,u,own,0,700,300);int w=-1;for(size_t i=0;i<u.size();i++)if(u[i].o==q&&(w<0||b.val[u[i].t][u[i].p]<b.val[u[w].t][u[w].p]))w=i;u.erase(u.begin()+w);nn[q]--;}}
  }}
 printf("avg len %.1f\n",len/games); printf("%-4s %6s %6s %6s %6s %6s %6s %6s\n","pow","y1","y3","y6","final","top%","solo%","surv%"); const char*nm=v[4]; vector<string> pn; {stringstream ss(nm);string t;while(getline(ss,t,','))pn.push_back(t);} 
 for(int q=0;q<P;q++)printf("%-4s %6.2f %6.2f %6.2f %6.2f %6.1f %6.1f %6.1f\n",pn[q].c_str(),y1[q]/games,y3[q]/games,y6[q]/games,fin[q]/games,100*top[q]/games,100*solo[q]/games,100*surv[q]/games);
 if(c>5)for(int i=0;i<N;i++)if(sc[i]&&home[i]<0){printf("%s:",code[i].c_str());for(int q=0;q<P;q++)if(first[i][q]/games>.02)printf(" %s %.0f",pn[q].c_str(),100*first[i][q]/games);puts("");}

 if(getenv("FLT")){ printf("FLEET share"); for(int y=1;y<=10;y++)printf(" %.3f",fs[y]/max(1.,ts[y])); for(int t=0;t<2;t++){double z=0;for(int k=0;k<4;k++)z+=oc[t][k]; printf(" | %s move %.2f support %.2f convoy %.2f hold %.2f",t?"fleet":"army",oc[t][0]/z,oc[t][1]/z,oc[t][2]/z,oc[t][3]/z);} printf(" | convoys/game %.2f success %.2f\n",cvn/games,cvok/max(1.,cvn)); }
 if(getenv("INT")){ puts("INT"); for(int y=1;y<=YM;y++){printf("Y%d",y);for(int q=0;q<P;q++)printf(" %.3f",dq[y][q]/games);for(int q=0;q<P;q++)printf(" %.3f",none_[y][q]/games);puts("");} printf("TOP");for(int q=0;q<P;q++)printf(" %.3f",tops[q]/max(1.,topn[q]));puts(""); for(int y:{1,2,4})for(int a=0;a<P;a++){printf("C%d",y);for(int b=0;b<P;b++)printf(" %.3f",fc[y][a][b]/games);puts("");} printf("FP");for(int q=0;q<P;q++)printf(" %.3f",pf[q]/max(1.,pt[q]));puts(""); }
}
