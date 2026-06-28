#include "TroubleRunner.h"

#include <memory>
#include "Trouble.h"
#include "LazySupporter.h"
#include "MoodySupporter.h"
#include "SpecialSupporter.h"
#include "LimitedSupporter.h"
#include "Supporter.h"

/*
A trouble is turned around among supporters, and the trouble will be handled by the supporter who can handle it.
There are four types of supporters below:
* LazySupporter doesn't handle any trouble
* MoodySupporter handles odd ID troubles
* SpecialSupporter handles a trouble of the target ID.
* LimitedSupporter handles troubles below the limit ID.
 */

void runTrouble() {
    std::unique_ptr<LazySupporter> emily(new LazySupporter("Emily"));
    std::unique_ptr<MoodySupporter> william(new MoodySupporter("William"));
    std::unique_ptr<SpecialSupporter> amelia(new SpecialSupporter("Amelia", 6));
    std::unique_ptr<LimitedSupporter> joseph(new LimitedSupporter("Joseph", 5));

    //Make a chain.
    emily->setNext(william.get())->setNext(amelia.get())->setNext(joseph.get());

    // Various troubles occurred.
    for (int i = 0; i < 10; i++) {
        std::unique_ptr<Trouble> trouble(new Trouble(i));
        emily->support(trouble.get());
    }
}