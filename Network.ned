// tictoc.ned

simple Txc
{
    parameters:
        // Volatile ensures a new random number is drawn every time we read this
        volatile double sendIaTime @unit(s);
        @display("i=block/routing");
    gates:
        inout gate[];
}

network Tictoc
{
    types:
        channel Channel extends ned.DelayChannel {
            delay = 100ms;
        }
    submodules:
        tic[6]: Txc;
    connections:
        // A simple mesh topology to test routing choices
        tic[0].gate++ <--> Channel <--> tic[1].gate++;
        tic[1].gate++ <--> Channel <--> tic[2].gate++;
        tic[2].gate++ <--> Channel <--> tic[3].gate++;
        tic[3].gate++ <--> Channel <--> tic[4].gate++;
        tic[4].gate++ <--> Channel <--> tic[5].gate++;
        tic[5].gate++ <--> Channel <--> tic[0].gate++;
        
        // Cross connections to give nodes more than 2 options
        tic[0].gate++ <--> Channel <--> tic[2].gate++;
        tic[1].gate++ <--> Channel <--> tic[4].gate++;
}