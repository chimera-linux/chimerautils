if libcrypto.found()
    eargs = ['-DHAVE_OPENSSL']
    edeps = [libcrypto]
else
    eargs = []
    edeps = []
endif

factor_prog = executable(
    'factor',
    ['factor.c', 'pr_tbl.c'],
    install: true,
    dependencies: edeps,
    c_args: eargs,
)

install_man('factor.6')
