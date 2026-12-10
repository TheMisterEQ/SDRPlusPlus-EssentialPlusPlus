#include <cassert>
#include <initializer_list>
#include "../Source/splitter_input.inc"
int main(){
    for(float scale: {1.0f,1.25f,1.5f,2.0f}){
        const float widgetY=100, height=300;
        const float scaleTop=widgetY+9*scale+(int)(height-50*scale)+2;
        const float scaleBottom=scaleTop+40*scale-1;
        auto hit=[&](float x,float y){return native_splitter_hit(x,y,100,900,scaleBottom,scaleTop,scaleBottom+1,800,scale,true);};
        assert(hit(500,400)); assert(!hit(500,400-5*scale)); assert(!hit(500,400+5*scale));
        assert(!hit(1000,400));
    }
    NativeSplitterGesture g;
    assert(g.forward(true,false,false,true)); // hover
    assert(!g.forward(true,true,true,false)); // popup/pan owns input
    assert(!g.forward(true,false,true,true)); // drag started elsewhere
    assert(g.forward(true,true,true,true)); // start
    assert(g.forward(false,false,true,false)); // cross plot or panel
    assert(g.forward(false,false,false,false)); // release
    assert(!g.active);
    assert(!g.forward(false,true,true,true));
}
