#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <windows.h>

#define OUT
#define bool uint8_t
#define inf 0x7FFFFFFF
#define len(a) (sizeof(a)/sizeof(*a))
#define FOR(a,b,c) for(int32_t a=(b); a < (c); a++)
#define abs(a) ( (a)<0 ? -(a) : (a) )
// They are already defined in <windows.h>
//#define min(a,b) ( (a)<(b) ? (a) : (b) )
//#define max(a,b) ( (a)>(b) ? (a) : (b) )


typedef struct {
	int32_t i;
	int32_t j;
} cord;

bool cordneq(cord a, cord b){
	return (a.i!=b.i) || (a.j!=b.j);
}

// Returns non-zero if path is found, zero otherwise.
bool SearchDjkstra(const int32_t n, const bool graph[n][n], const cord from, const cord to, OUT cord path[n*n])
{
	if(graph[from.i][from.j]==0){
		return 0;
	}
	if(graph[to.i][to.j]==0){
		return 0;
	}
	
	bool visited[n][n];
	int32_t G[n][n];
	cord prev[n][n];
	cord curr=from;
	FOR(i,0,n){
		FOR(j,0,n){
			G[i][j]=inf;
			visited[i][j]=0;
			prev[i][j].i=0;
			prev[i][j].j=0;
		}
	}
	
	G[from.i][from.j]=0;
	
	int32_t di[]={1, -1,  0,  0};
	int32_t dj[]={0,  0,  1, -1};
	
	while(cordneq(curr, to)){
		visited[curr.i][curr.j]=1;
		FOR(i,0,len(di)){
			uint32_t ni = curr.i + di[i], nj = curr.j + dj[i];
			if(ni<0 || nj<0 || ni>=n || nj>=n){
				continue;
			}
			if(graph[ni][nj]==0){
				continue;
			}
			if( G[ni][nj] > G[curr.i][curr.j]+1){
				G[ni][nj] = G[curr.i][curr.j]+1;
				prev[ni][nj]=curr;
			}
		}
		cord new = {-1,0};
		FOR(i,0,n){
			FOR(j,0,n){
				if(G[i][j]==inf || visited[i][j]==1 || graph[i][j]==0){
					continue;
				}
				if(new.i == -1){
					new.i=i;
					new.j=j;
				}
				if(G[i][j] < G[new.i][new.j]){
					new.i=i;
					new.j=j;
				}
			}
		}
		if(new.i==-1){
			return 0;
		}
		curr=new;
	}
	
	int32_t i=0;
	while(cordneq(curr, from)){
		path[i]=curr;
		i++;
		curr=prev[curr.i][curr.j];
	}
	path[i]=from;
	
	return 1;
}

// Heuristic
int32_t H(int32_t fi, int32_t fj, int32_t ti, int32_t tj){
	return abs(fi-ti)+abs(fj-tj);
}

// Returns non-zero if path is found, zero otherwise.
bool SearchAStar(int32_t n, bool graph[n][n], cord from, cord to, OUT cord path[n*n])
{
	if(graph[from.i][from.j]==0){
		return 0;
	}
	if(graph[to.i][to.j]==0){
		return 0;
	}
	
	bool visited[n][n];
	int32_t G[n][n];
	cord prev[n][n];
	cord curr=from;
	FOR(i,0,n){
		FOR(j,0,n){
			G[i][j]=inf;
			visited[i][j]=0;
			prev[i][j].i=0;
			prev[i][j].j=0;
		}
	}
	
	G[from.i][from.j]=0;
	
	int32_t di[]={1, -1,  0,  0};
	int32_t dj[]={0,  0,  1, -1};
	
	while(cordneq(curr, to)){
		visited[curr.i][curr.j]=1;
		FOR(i,0,len(di)){
			uint32_t ni = curr.i + di[i], nj = curr.j + dj[i];
			if(ni<0 || nj<0 || ni>=n || nj>=n){
				continue;
			}
			if(graph[ni][nj]==0){
				continue;
			}
			if( G[ni][nj] > G[curr.i][curr.j]+1){
				G[ni][nj] = G[curr.i][curr.j]+1;
				prev[ni][nj]=curr;
			}
		}
		cord new = {-1,0};
		FOR(i,0,n){
			FOR(j,0,n){
				if(G[i][j]==inf || visited[i][j]==1 || graph[i][j]==0){
					continue;
				}
				if(new.i == -1){
					new.i=i;
					new.j=j;
				}
				if(G[i][j]+H(i,j,to.i,to.j) < G[new.i][new.j]+H(new.i,new.j,to.i,to.j)){
					new.i=i;
					new.j=j;
				}
			}
		}
		if(new.i==-1){
			return 0;
		}
		curr=new;
	}
	
	int32_t i=0;
	while(cordneq(curr, from)){
		path[i]=curr;
		i++;
		curr=prev[curr.i][curr.j];
	}
	path[i]=from;
	
	return 1;
}


void FillGraph(int32_t n, OUT bool graph[n][n],  uint32_t wall_chance_percentage)
{
	FOR(i,0,n){
		FOR(j,0,n){
			if( (rand()%100) < wall_chance_percentage){
				graph[i][j] = 0;
			}else{
				graph[i][j] = 1;
			}
		}
	}
}


int main(){
	srand(time(0));
	LARGE_INTEGER frequency, start, end;
	double seconds;
	QueryPerformanceFrequency(&frequency);
		
	FILE* res = fopen("graph_result.txt","w");
	for(int32_t chance = 0; chance<=90; chance+=10){
		fprintf(res,"Wall chance %d%%\n",chance);
		printf("Wall chance %2d%%\n",chance);
		fflush(res);
		for(int32_t n=10; n<=100; n+=10){
			printf("Size %5d 00%%",n);
			int blocked=0;
			double tA=0, tD=0, tAB=0, tDB=0;
			FOR(i,0,100){
				printf("\b\b\b%2d%%",i);
				bool foundA, foundD;
				bool graph[n][n];
				cord path[n*n];
				cord from = {0,0};
				cord to = {n-1,n-1};
			
				FillGraph(n, graph, chance);
				graph[from.i][from.j]=1;
				graph[to.i][to.j]=1;
				
				QueryPerformanceCounter(&start);
				foundA = SearchAStar(n, graph, from, to, path);
				QueryPerformanceCounter(&end);
				seconds = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
				
				if(foundA){
					tA+=seconds;
				}else{
					blocked++;
					tAB+=seconds;
				}
				
				QueryPerformanceCounter(&start);
				foundD = SearchDjkstra(n, graph, from, to, path);
				QueryPerformanceCounter(&end);
				seconds = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
				
				if(foundD){
					tD+=seconds;
				}else{
					tDB+=seconds;
				}
				
				if(foundA != foundD){ // This should be impossible, but just in case
					printf("\n\n!!! ERROR ERROR ERROR !!!\n\n");
					fclose(res);
					return 1;
				}
				
			}
			
			tA/= 100-blocked ;
			tD/= 100-blocked ;
			if(blocked > 0){
				tAB/= blocked ;
				tDB/= blocked ;
			}
			
			fprintf(res, "%3d, %3d, %2.6f, %2.6f, %2.6f, %2.6f\n",n,blocked,tA,tD,tAB,tAB);
			fflush(res);
			printf("\n");
		}
		fprintf(res,"\n");
	}
	fclose(res);
}


/*
int main(){
	srand(time(0));
	int32_t n = 20;
	bool graph[n][n];
	cord path[n*n];
	cord from = {0,0};
	cord to = {n-1,n-1};
	
	FillGraph(n, graph, 90);
	graph[from.i][from.j]=1;
	graph[to.i][to.j]=1;
	
	bool found = SearchAStar(n, graph, from, to, path);
	
	FOR(i,0,n){
		FOR(j,0,n){
			printf(graph[i][j]?".":"#");
		}
		printf("\n");
	}
	
	printf("%d\n",found);
	if(found){
		int32_t it=0;
		cord curr = path[it];
		while(cordneq(curr,from)){
			graph[curr.i][curr.j]=2;
			it++;
			curr=path[it];
		}
		graph[curr.i][curr.j]=2;
		FOR(i,0,n){
			FOR(j,0,n){
				printf(graph[i][j]==0?"#":(graph[i][j]==1?".":"*"));
			}
			printf("\n");
		}
	}
	return 0;
}
*/