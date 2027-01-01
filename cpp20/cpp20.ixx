module;

//#include <iostream>

export module cpp20;

export namespace cpp20 {

    void main();

    // A class that's being exported
    class Consumer
    {
    public:
        void consume();
    };

}
