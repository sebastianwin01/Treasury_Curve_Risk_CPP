# Project status and remaining roadmap

Reviewed December 5, 2026 on `feature/bond-class` at `613dfb3`.

## Verified baseline

A fresh CMake build succeeded. Running `treasury_curve_cli` printed the scaffold banner. Both files under `tests/` are empty and `ctest -N` reported zero tests.

A temporary C++ driver called the existing `Bond::cashFlows` and `priceFromYTM` functions with the [benchmark inputs](data/sample/known_price_cases.csv). The 2Y coupon bond paid $2, $2, $2 and $102 at half-year intervals. Its price was $98.119012895995 at 5% YTM and $100 at 4%. The zero-coupon case returned $90.595064479976. All three prices agree with the fixture within $0.0000001. These spot checks establish a starting point for permanent regression tests.

`CurveTrade.h` declares the trade types, constructors and parallel DV01 function. `CurveTrade.cpp` contains only a comment. The CLI currently references none of those functions.

## Remaining work in dependency order

| Phase | Next change | Evidence needed to close the phase |
|---|---|---|
| 1. Validate existing pricing | Fill the bond and pricing test files and register both with CTest. Check that the period count fits the supported integer range before conversion in `Bond::totalPeriods`, and ensure the cash-flow loop is safe at the upper bound. | CTest runs both suites. Assert payment dates and amounts, all three CSV prices within $1e-7, decreasing price as yield rises, and clear rejection of invalid inputs including unsupported period counts. |
| 2. Recover yield | Add bracketed bisection to BondPricing with documented tolerances and an iteration limit. | Recover 5% from the discount benchmark. Cover endpoint roots, invalid target prices, unbracketed yields and iteration exhaustion. |
| 3. Calculate bond risk | Implement Macaulay duration, modified duration, convexity and dollar DV01 per reference face. | Check the duration identity and compare derivatives with independent bumped prices. Verify DV01 units using half the price difference between −1 bp and +1 bp. |
| 4. Size the two legs | Implement the existing CurveTrade declarations. Use calculated DV01 per dollar of face to size the 10Y leg against the 2Y anchor. | The steepener is long 2Y and short 10Y. The flattener reverses both signs. Signed parallel DV01 is zero within a documented tolerance and scales correctly across reference face amounts. |
| 5. Evaluate shocks | Compute first-order P&L, full two-YTM repricing and their difference for +10/+10, +5/+15 and +15/+5 bp (2Y/10Y). | Steepener first-order results are near zero, positive and negative respectively. Reversing the trade reverses P&L. Check the full result against independently repriced legs, including the parallel convexity residual. |
| 6. Integrate and verify | Replace the CLI banner with a reproducible example showing bond inputs, prices, risk, signed notionals and the three-row hypothetical P&L table. Run all registered tests from a fresh build. | One documented invocation prints both P&L estimates and the difference in USD. The full suite passes from a clean checkout. |
| 7. Interpret results | Capture the CLI table with its inputs and explain the hedge, signs and repricing differences. Refresh the stale repository descriptions in the README and architecture guide. | A reader can reproduce the table and distinguish the model outputs from the illustrative $0 / +$7,600 / −$7,600 arithmetic fixture. |
| 8. Deliver the report | Prepare the FQE report or presentation with the research question, methods, benchmark evidence, results and limitations. | A reviewer can build the program, run the tests and reproduce the reported results using the README alone. |

**First work session.** Start with Phase 1 in [the validation plan](docs/06_validation_plan.md). Record each passing phase's commit SHA, test command and numerical tolerances here. The [eight-week plan](docs/07_eight_week_roadmap.md) provides the original time budget.

The MVP ends with immediate hypothetical YTM shocks. Historical spread analysis and zero-curve pricing are optional extensions. Historical portfolio backtesting, financing and predictive models are outside the required scope.
