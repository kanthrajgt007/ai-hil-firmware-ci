import subprocess
from pathlib import Path
from mcp.server import MCPServer

mcp = MCPServer("AI-HIL-Simulation-Lab")
PROJECT_ROOT = Path(__file__).parent.resolve()

@mcp.tool()
def static_check_and_build() -> str:
    """Run cppcheck static analysis and compile firmware/main.c."""
    src = PROJECT_ROOT / "firmware" / "main.c"
    out = PROJECT_ROOT / "firmware" / "target.elf"
    
    lint = subprocess.run(
        ["cppcheck", "--enable=warning,style", str(src)],
        capture_output=True, text=True
    )
    build = subprocess.run(
        ["gcc", "-g", "-O0", "-o", str(out), str(src)],
        capture_output=True, text=True
    )
    return (
        f"=== cppcheck ===\n{lint.stderr or 'No issues'}\n"
        f"=== build (rc={build.returncode}) ===\n{build.stderr or 'Build succeeded'}"
    )

@mcp.tool()
def run_hil_pytest() -> str:
    """Run automated Pytest HIL checks against the compiled target binary."""
    result = subprocess.run(
        ["pytest", "test_hil.py", "-v", "--tb=short"],
        cwd=str(PROJECT_ROOT),
        capture_output=True, text=True
    )
    return f"Exit code: {result.returncode}\n{result.stdout}\n{result.stderr}"

@mcp.tool()
def inspect_crash_backtrace() -> str:
    """Inspect a crashing firmware run using GDB batch mode and return the faulting line."""
    binary = PROJECT_ROOT / "firmware" / "target.elf"
    gdb_cmd = [
        "gdb", "-batch",
        "-ex", "run",
        "-ex", "bt",
        "-ex", "info locals",
        "-ex", "quit",
        str(binary)
    ]
    res = subprocess.run(gdb_cmd, input="CRASH\n", capture_output=True, text=True)
    return res.stdout + "\n" + res.stderr

if __name__ == "__main__":
    mcp.run()
