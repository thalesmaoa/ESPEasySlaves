Import("env")

env.Append(
    # Use the semihosted version of the syscalls
    LINKFLAGS=[
        "--specs=rdimon.specs"
    ],
    LIBS=[
        "rdimon",
    ],
)