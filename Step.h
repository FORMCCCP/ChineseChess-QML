#pragma once

class Step
{
public:
    Step(int frow, int fcol, int trow, int tcol, int moveid, int killid)
        : frow_(frow)
        , fcol_(fcol)
        , trow_(trow)
        , tcol_(tcol)
        , moveid_(moveid)
        , killid_(killid)
    {
    }

    int getFrow() const { return frow_; }
    int getFcol() const { return fcol_; }
    int getTrow() const { return trow_; }
    int getTcol() const { return tcol_; }
    int getMoveid() const { return moveid_; }
    int getKillid() const { return killid_; }

private:
    int frow_ = 0;
    int fcol_ = 0;
    int trow_ = 0;
    int tcol_ = 0;
    int moveid_ = -1;
    int killid_ = -1;
};
