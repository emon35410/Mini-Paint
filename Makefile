CXX = g++
CXXFLAGS = -O2 -Wall
SRCS = main.cpp state.cpp algorithms.cpp canvas.cpp ui.cpp

ifeq ($(OS),Windows_NT)
    TARGET = MiniPaint.exe
    LIBS = -lfreeglut -lopengl32 -lglu32
else
    TARGET = MiniPaint
    LIBS = -lglut -lGLU -lGL
endif

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET) *.o
