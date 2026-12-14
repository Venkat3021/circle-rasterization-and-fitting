#include <GLUT/glut.h>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
#include <cstdlib>


namespace {
constexpr int N = 20;
struct Point { double x, y; };
struct Circle { double x=0, y=0, r=0; bool valid=false; };
enum class Mode { Raster, Fit };
Mode mode = Mode::Raster;
int winW = 800, winH = 800;
bool dragging = false, hasCircle = false, hasFit = false;
Point start{}, currentMouse{};
Circle original{}, inner{}, outer{}, fitted{};
std::vector<bool> selected(N*N, false);
std::string statusMessage = "";

void color(float r,float g,float b){ glColor3f(r,g,b); }
void text(float x,float y,const std::string& s){ glRasterPos2f(x,y); for(unsigned char c:s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,c); }
double spacing(){ return std::min(winW-100,winH-150)/double(N); }
Point gridPoint(int row,int col){ double s=spacing(), size=s*N; double x0=(winW-size)/2.0, y0=105+(winH-105-size)/2.0; return {x0+(col+.5)*s,y0+(row+.5)*s}; }
Point mousePoint(int x,int y){ return {double(x),double(y)}; }
double dist(Point a,Point b){ return std::hypot(a.x-b.x,a.y-b.y); }
void circle(const Circle& c,float r,float g,float b,float width=2){ if(!c.valid)return; color(r,g,b); glLineWidth(width); glBegin(GL_LINE_LOOP); for(int i=0;i<120;++i){ double a=2*M_PI*i/120; glVertex2d(c.x+c.r*cos(a),c.y+c.r*sin(a)); } glEnd(); glLineWidth(1); }
void pointDot(Point p,bool active){ color(active?0.10f:0.58f,active?0.38f:0.58f,active?0.90f:0.58f); glPointSize(8); glBegin(GL_POINTS); glVertex2d(p.x,p.y); glEnd(); }
void reset(){ statusMessage = ""; std::fill(selected.begin(),selected.end(),false); dragging=hasCircle=hasFit=false; original=inner=outer=fitted=Circle{}; }
void rasterize(){ std::fill(selected.begin(),selected.end(),false); double best=1e100,minR=1e100,maxR=0; int nearest=-1; double tol=spacing()*0.55; for(int r=0;r<N;++r)for(int c=0;c<N;++c){ int i=r*N+c; Point p=gridPoint(r,c); double d=dist(p,start), e=std::fabs(d-original.r); if(e<best){best=e;nearest=i;} if(e<=tol){selected[i]=true;minR=std::min(minR,d);maxR=std::max(maxR,d);} } if(std::none_of(selected.begin(),selected.end(),[](bool v){return v;})&&nearest>=0){selected[nearest]=true;Point p=gridPoint(nearest/N,nearest%N);minR=maxR=dist(p,start);} inner={start.x,start.y,minR,true}; outer={start.x,start.y,maxR,true}; }
bool fitCircle(Circle& out){ std::vector<Point> p; for(int r=0;r<N;++r)for(int c=0;c<N;++c)if(selected[r*N+c])p.push_back(gridPoint(r,c)); if(p.size()<3){std::cerr<<"Select at least three points before fitting.\n";return false;} double a[3][4]{}; for(auto q:p){double v[3]={q.x,q.y,1}, z=-(q.x*q.x+q.y*q.y);for(int i=0;i<3;++i){for(int j=0;j<3;++j)a[i][j]+=v[i]*v[j];a[i][3]+=v[i]*z;}} for(int col=0;col<3;++col){int piv=col;for(int r=col+1;r<3;++r)if(std::fabs(a[r][col])>std::fabs(a[piv][col]))piv=r;if(std::fabs(a[piv][col])<1e-10){std::cerr<<"Selected points are collinear or degenerate.\n";return false;}for(int k=col;k<4;++k)std::swap(a[col][k],a[piv][k]);double d=a[col][col];for(int k=col;k<4;++k)a[col][k]/=d;for(int r=0;r<3;++r)if(r!=col){double f=a[r][col];for(int k=col;k<4;++k)a[r][k]-=f*a[col][k];}} double A=a[0][3],B=a[1][3],C=a[2][3],r2=(A*A+B*B)/4-C;if(!(r2>0)||!std::isfinite(r2)){std::cerr<<"The selected points do not produce a valid circle.\n";return false;}out={-A/2,-B/2,std::sqrt(r2),true}; statusMessage="Best-fit circle calculated."; return true; }
void display(){ glClearColor(1,1,1,1);glClear(GL_COLOR_BUFFER_BIT); glMatrixMode(GL_PROJECTION);glLoadIdentity();gluOrtho2D(0,winW,winH,0);glMatrixMode(GL_MODELVIEW);glLoadIdentity(); color(.12f,.12f,.12f); text(22,32,mode==Mode::Raster?"Problem 1: Drag to draw a circle; circumference grid points are highlighted.":"Problem 2: Click grid points; press G to fit, C to clear.");
 double s=spacing(),size=s*N,x0=(winW-size)/2.0,y0=105+(winH-105-size)/2.0; color(.82f,.82f,.82f);glBegin(GL_LINES);for(int i=0;i<=N;++i){double x=x0+i*s,y=y0+i*s;glVertex2d(x,y0);glVertex2d(x,y0+size);glVertex2d(x0,y);glVertex2d(x0+size,y);}glEnd();
 for(int r=0;r<N;++r)for(int c=0;c<N;++c)pointDot(gridPoint(r,c),selected[r*N+c]);
 if(mode==Mode::Raster){if(dragging){Circle preview{start.x,start.y,dist(start,currentMouse),true};circle(preview,.10f,.30f,.85f,3);}else if(hasCircle){circle(original,.10f,.30f,.85f,3);circle(inner,.85f,.15f,.15f,1);circle(outer,.85f,.15f,.15f,1);}}else if(hasFit)circle(fitted,.10f,.30f,.85f,3);
 if(!statusMessage.empty()){ color(.80f,.08f,.08f); text(22,62,statusMessage); }\n glutSwapBuffers(); }
void reshape(int w,int h){winW=std::max(w,300);winH=std::max(h,300);glViewport(0,0,winW,winH);glutPostRedisplay();}
void mouse(int button,int state,int x,int y){if(button!=GLUT_LEFT_BUTTON)return;Point p=mousePoint(x,y);if(mode==Mode::Raster){if(state==GLUT_DOWN){reset();start=currentMouse=p;dragging=true;}else if(dragging){currentMouse=p;original={start.x,start.y,dist(start,currentMouse),true};dragging=false;hasCircle=true;rasterize();}}else if(state==GLUT_DOWN){double best=1e100;int idx=-1;for(int r=0;r<N;++r)for(int c=0;c<N;++c){double d=dist(p,gridPoint(r,c));if(d<best){best=d;idx=r*N+c;}}if(idx>=0&&best<spacing()*.48){selected[idx]=!selected[idx];hasFit=false;}}glutPostRedisplay();}
void motion(int x,int y){if(mode==Mode::Raster&&dragging){currentMouse=mousePoint(x,y);glutPostRedisplay();}}
void keyboard(unsigned char k,int,int){if(k==27)std::exit(0);if(mode==Mode::Fit){if(k=='c'||k=='C')reset();if(k=='g'||k=='G'){hasFit=fitCircle(fitted);}}glutPostRedisplay();}
}
int main(int argc,char**argv){if(argc>1&&std::string(argv[1])=="--fit")mode=Mode::Fit;glutInit(&argc,argv);glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);glutInitWindowSize(winW,winH);glutCreateWindow(mode==Mode::Raster?"Articulus - Circle Rasterization":"Articulus - Best-Fit Circle");glutDisplayFunc(display);glutReshapeFunc(reshape);glutMouseFunc(mouse);glutMotionFunc(motion);glutKeyboardFunc(keyboard);glutMainLoop();return 0;}
