#!/usr/bin/env python3
import os
import pty
import sys
import time

def main():
    cmd = ['./build/CacheSync']
    master, slave = pty.openpty()
    pid = os.fork()
    if pid == 0:
        # child: execute the command attached to the slave pty
        os.setsid()
        os.dup2(slave, 0)
        os.dup2(slave, 1)
        os.dup2(slave, 2)
        try:
            os.execvp(cmd[0], cmd)
        except Exception as e:
            print('exec failed:', e, file=sys.stderr)
            sys.exit(1)

    # parent: interact with the child via master fd
    os.close(slave)
    buffer = b''
    sent_choice = False
    # timeout (seconds) to keep reading after sending the choice
    try:
        timeout = float(os.environ.get('RUN_TIMEOUT', '3'))
    except Exception:
        timeout = 3.0
    start_time_after_choice = None
    try:
        while True:
            try:
                data = os.read(master, 1024)
            except OSError:
                break
            if not data:
                break
            sys.stdout.buffer.write(data)
            sys.stdout.buffer.flush()
            buffer += data
            # look for the prompt and send choice '3' once
            if (not sent_choice) and (b'Choice [1-3]' in buffer or b'Choice [1-3]:' in buffer):
                os.write(master, b'3\n')
                sent_choice = True
                # start timeout countdown once we send choice
                start_time_after_choice = time.time()
            # stop after timeout seconds after sending the choice
            if sent_choice and start_time_after_choice is not None and (time.time() - start_time_after_choice) > timeout:
                break
            # if the program prints a quit prompt or finishes, wait a bit and exit
        # give child time to exit
        time.sleep(0.1)
    finally:
        try:
            os.close(master)
        except Exception:
            pass

if __name__ == '__main__':
    main()
