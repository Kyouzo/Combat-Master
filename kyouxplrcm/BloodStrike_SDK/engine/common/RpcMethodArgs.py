# Module: engine.common.RpcMethodArgs

class any(object):
    """[asiocore]rpc_arg_any type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class bin(object):
    """[asiocore]rpc_arg_bin type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class bool(object):
    """[asiocore]rpc_arg_bool type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

COMPONENT = 'Client'
class ConvertError(ValueError):
    add_note = None
    args = None
    with_traceback = None

class customtype(object):
    """[asiocore]rpc_arg_customtype type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class dict(object):
    """[asiocore]rpc_arg_dict type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class entityid(object):
    """[asiocore]rpc_arg_entityid type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class float(object):
    """[asiocore]rpc_arg_float type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class IdManager(object):
    def bytes2id(bytes): ...
    def genid(): ...
    def id2bytes(uid): ...
    def id2str(uid): ...
    def is_valid_id(entityid): ...
    def str2id(string): ...

class int(object):
    """[asiocore]rpc_arg_int type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class list(object):
    """[asiocore]rpc_arg_list type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class long(object):
    """[asiocore]rpc_arg_long type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class str(object):
    """[asiocore]rpc_arg_str type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

class tuple(object):
    """[asiocore]rpc_arg_tuple type"""
    convert = None
    get_type = None
    getname = None
    getnametype = None
    name = None

__file__ = 'D:\\Steam\\steamapps\\common\\BLOODSTRIKE\\Package\\Script\\Python/engine/common/RpcMethodArgs.py'
__name__ = 'engine.common.RpcMethodArgs'
__package__ = 'engine.common'
