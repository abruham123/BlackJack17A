/* 
 * File:   AbsPlayer.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Abstract base class for anyone sitting at the table.
 *          Matches the course AbsPlayer pattern: pure virtuals and
 *          a name that derived classes can reach through protected.
 */

#ifndef ABSPLAYER_H
#define ABSPLAYER_H

#include <string>
using namespace std;

class AbsPlayer {
    protected:
        char name[32];
        string displayName;

    public:
        AbsPlayer();
        virtual ~AbsPlayer();
        void setName(const char nm[]);
        const char *getName() const { return name; }
        string getDisplayName() const { return displayName; }
        virtual void show() const = 0;
        virtual int getValue() const = 0;
};

#endif /* ABSPLAYER_H */
