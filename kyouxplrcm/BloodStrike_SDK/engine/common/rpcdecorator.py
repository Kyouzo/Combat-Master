# Module: engine.common.rpcdecorator

ANY_SERVER = 48
ANY_SOURCES = 15
CLIENT_ANY = 2
CLIENT_EXPOSED = 8
CLIENT_ONLY = 1
CLIENT_SERVER = 5
CLIENT_STUB = 8
COMPONENT = 'Client'
CROSS_SERVER = 32
EXPOSED_TO_CLIENT = 3
EXPOSED_TO_SERVER = 12
ORDINARY_SERVER = 16
SERVER_EXPOSED = 7
SERVER_ONLY = 4
__file__ = 'D:\\Steam\\steamapps\\common\\BLOODSTRIKE\\Package\\Script\\Python/engine/common/rpcdecorator.py'
__name__ = 'engine.common.rpcdecorator'
__package__ = 'engine.common'
def copy_rpc_decorator(dst, src): ...

def is_exposed_rpc(func): ...

def is_not_exposed_to_client(func): ...

def is_not_exposed_to_server(func): ...

def is_rpc_method(func): ...

def rpc_call(func, parameters): ...

def rpc_method(rpctype, *types): ...

