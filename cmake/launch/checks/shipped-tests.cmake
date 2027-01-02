# The simulation's tests on the code that people download: with the recorded profile and with optimization across files.
scfa_check_setup("apt-get install" "toolchain.sh --client" "ScfaStockEffects.cmake")
scfa_check_run(node .github/scripts/shipped-form.js)
scfa_check_only_on_github("its build takes an hour and more: scfa test shipped headless does it here" "test shipped")
