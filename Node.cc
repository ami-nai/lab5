// Txc.cc

#include <omnetpp.h>

using namespace omnetpp;

class Txc : public cSimpleModule
{
  private:
    cMessage *timerEvent; // Pointer to the self-message used for timing

  public:
    Txc();
    virtual ~Txc();

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void forwardMessage(cMessage *msg);
    virtual void generateNewMessage();
};

Define_Module(Txc);

Txc::Txc()
{
    timerEvent = nullptr;
}

Txc::~Txc()
{
    cancelAndDelete(timerEvent);
}

void Txc::initialize()
{
    // Create the timer object
    timerEvent = new cMessage("timer");

    // Schedule the first message generation
    scheduleAt(simTime() + par("sendIaTime"), timerEvent);
}

void Txc::handleMessage(cMessage *msg)
{
    if (msg == timerEvent) {
        // 1. Logic for Self-Messages (The Generator)

        // Generate and send a new data packet
        generateNewMessage();

        // Reschedule the timer for the next generation interval
        // par("sendIaTime") will return a new random value (exponential) here
        scheduleAt(simTime() + par("sendIaTime"), timerEvent);
    }
    else {
        // 2. Logic for Incoming Data Packets (The Router)

        // If the message is not the timer, it's a packet from another node.
        // We forward it using our improved routing logic.
        forwardMessage(msg);
    }
}

void Txc::generateNewMessage()
{
    // Create a new packet to send out
    char msgName[20];
    sprintf(msgName, "tic-%d", getId());
    cMessage *msg = new cMessage(msgName);

    EV << "Generating new message: " << msgName << endl;
    forwardMessage(msg);
}

void Txc::forwardMessage(cMessage *msg)
{
    int n = gateSize("gate");
    int k = -1;

    // --- Improved Random Routing Logic ---

    // Check if the message arrived via a gate (it's not a self-message or locally generated)
    cGate *arrivalGate = msg->getArrivalGate();

    if (n > 1 && arrivalGate != nullptr) {
        // If we have more than 1 gate and the message came from outside,
        // we strictly avoid sending it back to the arrival gate.
        int arrivalIndex = arrivalGate->getIndex();

        EV << "Message arrived on gate " << arrivalIndex << ". Rerouting..." << endl;

        do {
            k = intuniform(0, n - 1);
        } while (k == arrivalIndex); // Keep picking until k is NOT the arrival index
    }
    else {
        // Fallback: If n=1 (dead end) or message was locally generated (arrivalGate is NULL),
        // we just pick any random gate.
        k = intuniform(0, n - 1);
    }

    EV << "Forwarding message " << msg->getName() << " on gate " << k << endl;
    send(msg, "gate$o", k);
}
