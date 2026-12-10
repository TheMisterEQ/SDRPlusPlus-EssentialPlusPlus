// V41: SDR++ owns its FFT/waterfall separator, including mouse-up.
// Keep this independent of ImGui and the host ABI for regression testing.
static bool native_splitter_hit(float x,float y,float plotLeft,float plotRight,
                                float scaleBottom,float scaleTop,float wfTop,float wfBottom,
                                float scale,bool nativeLeftScale){
    if(!(scale>0.0f && scale<=8.0f && plotRight>plotLeft &&
         scaleBottom>scaleTop && wfBottom>wfTop))return false;
    // Native waterfall.cpp: fftHeight=int(FFTAreaHeight-50*scale),
    // freqAreaMax.y=widgetY+9*scale+fftHeight+1+40*scale.
    // Invert the integer truncation to recover the native separator Y.
    const float margin=50.0f*scale;
    const int whole=(int)margin;
    const int rounded=whole+(margin>(float)whole?1:0);
    const float separatorY=scaleBottom+(float)rounded-49.0f*scale-1.0f;
    const float left=plotLeft-(nativeLeftScale?50.0f*scale:0.0f);
    const float right=plotRight+10.0f*scale;
    const float tolerance=2.0f*scale;
    return x>left && x<right && y>=separatorY-tolerance && y<=separatorY+tolerance;
}
struct NativeSplitterGesture {
    bool active=false;
    // A native drag must reach processInputs on EVERY frame, including release.
    // Hover alone is forwarded only when another gesture does not own the mouse.
    bool forward(bool hit,bool clicked,bool down,bool canStart){
        if(active){active=down;return true;}
        if(!hit||!canStart)return false;
        if(clicked){active=down;return true;}
        return !down;
    }
};
