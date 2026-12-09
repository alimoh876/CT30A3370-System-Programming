#!/usr/bin/env python3
"""Independent regression tests for LUT Projects 1–3."""
import pathlib, subprocess, tempfile, struct, time, os
root=pathlib.Path(__file__).resolve().parent
for src in sorted(root.glob('Project-*/*.c')):
    subprocess.run(['gcc','-std=c11','-Wall','-Wextra','-Werror',str(src),'-o',str(src.with_suffix(''))],check=True)
    print('BUILD OK:',src.name)
with tempfile.TemporaryDirectory() as d:
    os.chdir(d)
    def run(p,*args,data=b''):
        return subprocess.run([str(root/p),*args],input=data,capture_output=True,timeout=10)
    def check(label,r,out=b'',err=b'',code=0):
        assert (r.stdout,r.stderr,r.returncode)==(out,err,code),(label,r.stdout[:100],r.stderr,r.returncode)
        print('PASS:',label)
    def put(n,b): pathlib.Path(n).write_bytes(b)
    p='Project-1/reverse'; print('\nPROJECT 1')
    put('a',b'hello\nthis\nis\na file\n'); expected=b'a file\nis\nthis\nhello\n'
    check('stdin',run(p,data=pathlib.Path('a').read_bytes()),expected)
    check('input file',run(p,'a'),expected)
    check('output file',run(p,'a','out')); assert pathlib.Path('out').read_bytes()==expected
    check('same file',run(p,'a','a'),err=b'Input and output file must differ\n',code=1)
    os.link('a','alias');check('hard link',run(p,'a','alias'),err=b'Input and output file must differ\n',code=1)
    check('missing input',run(p,'missing'),err=b"error: cannot open file 'missing'\n",code=1)
    check('invalid output',run(p,'a','missing/out'),err=b"error: cannot open file 'missing/out'\n",code=1)
    check('too many arguments',run(p,'a','b','c'),err=b'usage: reverse <input> <output>\n',code=1)
    check('long lines',run(p,data=b'x'*200000+b'\ny\n'),b'y\n'+b'x'*200000+b'\n')
    check('many lines',run(p,data=b'a\nb\n'*50000),b'b\na\n'*50000)
    check('empty input',run(p)); print('\nPROJECT 2')
    put('a',b'foo\nFoo\nbarfood\n');put('b',b'foo again\n');p='Project-2/my-cat'
    check('cat multiple files',run(p,'a','b'),b'foo\nFoo\nbarfood\nfoo again\n');check('cat no args',run(p));check('cat missing',run(p,'missing'),b'my-cat: cannot open file\n',code=1)
    p='Project-2/my-grep';check('grep case sensitive / multiple files',run(p,'foo','a','b'),b'foo\nbarfood\nfoo again\n');check('grep stdin',run(p,'foo',data=b'foo\nFoo\n'),b'foo\n');check('grep long line',run(p,'foo',data=b'x'*100000+b'foo\n'),b'x'*100000+b'foo\n');check('grep no args',run(p),b'my-grep: searchterm [file ...]\n',code=1);check('grep missing',run(p,'foo','missing'),b'my-grep: cannot open file\n',code=1)
    put('a',b'aaaa');put('b',b'aabbb\x00');z=struct.pack('=i',6)+b'a'+struct.pack('=i',3)+b'b'+struct.pack('=i',1)+b'\x00';p='Project-2/my-zip';check('zip exact binary / cross-file run',run(p,'a','b'),z);check('zip no args',run(p),b'my-zip: file1 [file2 ...]\n',code=1);put('z',z);p='Project-2/my-unzip';check('unzip round trip',run(p,'z'),b'aaaaaabbb\x00');check('unzip multiple files',run(p,'z','z'),b'aaaaaabbb\x00'*2);check('unzip no args',run(p),b'my-unzip: file1 [file2 ...]\n',code=1);put('bad',b'abc');check('unzip truncated record',run(p,'bad'),code=1)
    print('\nPROJECT 3');p='Project-3/wish';e=b'An error has occurred\n'
    def batch(s):put('batch',s.encode());return run(p,'batch')
    check('interactive prompt',run(p,data=b'echo hello\nexit\n'),b'wish> hello\nwish> ')
    check('batch and arguments',batch('echo hello world\nexit\n'),b'hello world\n')
    check('cd and pwd',batch('cd /tmp\npwd\n'),b'/tmp\n')
    check('path empty and reset',batch('path\necho no\npath /bin\necho yes\n'),b'yes\n',e)
    check('redirection without whitespace',batch('echo hello>out\n'));assert pathlib.Path('out').read_bytes()==b'hello\n'
    check('redirect stderr',batch('ls /definitely-not-existing>out\n'));assert b'definitely-not-existing' in pathlib.Path('out').read_bytes()
    check('invalid redirection',batch('echo x > a b\necho x >> a\n>out\n'),err=e*3)
    check('invalid builtins and command',batch('cd\nexit bad\nno_such_command\necho alive\n'),b'alive\n',e*3)
    check('missing batch',run(p,'missing'),err=e,code=1);check('too many args',run(p,'a','b'),err=e,code=1)
    t=time.monotonic();check('parallel commands',batch('sleep 1&sleep 1\necho done\n'),b'done\n');elapsed=time.monotonic()-t;assert elapsed<1.8;print(f'Parallel elapsed: {elapsed:.2f} s')
print('\nALL REGRESSION TESTS PASSED')
